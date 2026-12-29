// ============================================================================
// test_ui_regression.cpp - runtime-agnostic UI regression harness
// ============================================================================
// Runs synthetic UI fixtures (Python scripts that build widgets through the
// wndMgr module), snapshots the native CWindowManager window tree as canonical
// JSON and compares it against the committed goldens.
//
// The snapshot is taken from the native widget state, so the same fixture
// produces the same snapshot whichever script runtime (Python or .NET) created
// the widgets: the harness is runtime-agnostic and can be reused for the
// Python -> C# migration.
//
// Usage:
//   test_ui_regression [--update] [--fixtures DIR] [--golden DIR]

#include <Neoeter/Python/Host/StdAfx.h>
#include <Neoeter/Python/Bindings/StdAfx.h>
#include <Neoeter/Python/Bindings/PythonWindowManager.h>
#include <Neoeter/Python/Host/PythonLauncher.h>
#include <Neoeter/Python/Host/PythonModules.h>
#include <Neoeter/Python/Host/PythonUtils.h>
#include <Neoeter/IO/EterPackManager.h>
#include <Neoeter/Render/ResourceManager.h>

#include "support/UiSnapshot.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#ifndef UI_FIXTURES_DIR
#define UI_FIXTURES_DIR "fixtures/ui"
#endif
#ifndef UI_GOLDEN_DIR
#define UI_GOLDEN_DIR "golden/ui"
#endif

namespace
{

	namespace fs = std::filesystem;

	std::string ReadFile(const fs::path& path)
	{
		std::ifstream in(path, std::ios::binary);
		std::ostringstream ss;
		ss << in.rdbuf();
		return ss.str();
	}

	void WriteFile(const fs::path& path, const std::string& content)
	{
		std::ofstream out(path, std::ios::binary);
		out << content;
	}

	// Destroys the windows the fixtures created. The layers themselves stay:
	// they are part of the manager and must keep their state across fixtures.
	void ResetWindows(UI::CWindowManager& manager)
	{
		for (UI::CWindow* layer : manager.GetLayerWindowList())
		{
			if (!layer)
				continue;
			std::vector<UI::CWindow*> children(layer->GetChildren().begin(), layer->GetChildren().end());
			for (UI::CWindow* child : children)
			{
				if (child)
					manager.DestroyWindow(child);
			}
		}
	}

	int RunFixture(const fs::path& fixture, const fs::path& goldenDir, bool update)
	{
		CPythonLauncher& launcher = CPythonLauncher::Instance();
		UI::CWindowManager& manager = UI::CWindowManager::Instance();
		ResetWindows(manager);

		if (!launcher.RunFile(fixture.string().c_str()))
		{
			std::printf("[FAIL] %s: script error\n", fixture.filename().string().c_str());
			return 1;
		}

		const std::string snapshot = ui_test::SnapshotWindowManager(manager);
		const fs::path golden = goldenDir / (fixture.stem().string() + ".json");

		if (update)
		{
			WriteFile(golden, snapshot);
			std::printf("[update] %s\n", golden.filename().string().c_str());
			return 0;
		}

		if (!fs::exists(golden))
		{
			std::printf("[FAIL] %s: missing golden %s (run with --update)\n",
						fixture.filename().string().c_str(), golden.string().c_str());
			return 1;
		}

		const std::string expected = ReadFile(golden);
		if (expected == snapshot)
		{
			std::printf("[PASS] %s\n", fixture.filename().string().c_str());
			return 0;
		}

		std::printf("[FAIL] %s: snapshot differs from %s\n", fixture.filename().string().c_str(),
					golden.filename().string().c_str());
		std::istringstream a(expected);
		std::istringstream b(snapshot);
		std::string la;
		std::string lb;
		int line = 1;
		while (std::getline(a, la) && std::getline(b, lb))
		{
			if (la != lb)
			{
				std::printf("  line %d:\n    golden:   %s\n    snapshot: %s\n", line, la.c_str(), lb.c_str());
				break;
			}
			++line;
		}
		return 1;
	}

} // namespace

int main(int argc, char** argv)
{
	fs::path fixturesDir = UI_FIXTURES_DIR;
	fs::path goldenDir = UI_GOLDEN_DIR;
	bool update = false;

	for (int i = 1; i < argc; ++i)
	{
		const std::string arg = argv[i];
		if (arg == "--update")
			update = true;
		else if (arg == "--fixtures" && i + 1 < argc)
			fixturesDir = argv[++i];
		else if (arg == "--golden" && i + 1 < argc)
			goldenDir = argv[++i];
		else
		{
			std::printf("usage: %s [--update] [--fixtures DIR] [--golden DIR]\n", argv[0]);
			return 2;
		}
	}

	// Widgets that reference textures (number lines, image boxes) go through
	// the pack manager; an empty instance makes those lookups fail cleanly.
	CEterPackManager packManager;
	CResourceManager resourceManager;
	CPythonGraphic graphic;
	UI::CWindowManager windowManager;
	CPythonLauncher launcher;
	if (!launcher.Create("test.ui_regression"))
	{
		std::printf("[FAIL] cannot create the Python runtime\n");
		return 1;
	}
	initwndMgr();
	initgrp();
	initgrpImage();
	initgrpText();
	initgrpThing();

	std::vector<fs::path> fixtures;
	for (const auto& entry : fs::directory_iterator(fixturesDir))
	{
		if (entry.path().extension() == ".py")
			fixtures.push_back(entry.path());
	}
	std::sort(fixtures.begin(), fixtures.end());

	if (fixtures.empty())
	{
		std::printf("[FAIL] no fixtures in %s\n", fixturesDir.string().c_str());
		return 1;
	}

	int failures = 0;
	for (const fs::path& fixture : fixtures)
		failures += RunFixture(fixture, goldenDir, update);

	std::printf("[summary] %zu fixtures, %d failed\n", fixtures.size(), failures);
	return failures == 0 ? 0 : 1;
}
