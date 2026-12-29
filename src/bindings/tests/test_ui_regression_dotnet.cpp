// ============================================================================
// test_ui_regression_dotnet.cpp - .NET runtime parity for the UI harness
// ============================================================================
// Runs the C# UI fixtures (Neoeter.Scripting.UiFixtures, one entry per fixture
// name) through the CoreCLR scripting runtime, snapshots the native
// CWindowManager window tree after each one and compares it against the SAME
// goldens the Python harness uses. Equal snapshots from both runtimes prove the
// runtime-neutral wndMgr modules behave identically.
//
// Usage:
//   test_ui_regression_dotnet <dotnet hosting dir> <UiFixtures.dll> <golden dir>

#include <Neoeter/Python/Bindings/StdAfx.h>
#include <Neoeter/Python/Bindings/PythonWindowManager.h>
#include <Neoeter/Python/Host/PythonModules.h>
#include <Neoeter/DotNet/DotNetRuntime.h>
#include <Neoeter/IO/EterPackManager.h>
#include <Neoeter/Render/ResourceManager.h>
#include <Neoeter/Script/Script.h>

#include "support/UiSnapshot.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace
{

	namespace fs = std::filesystem;

	std::string g_goldenDir;

	std::string ReadFile(const fs::path& path)
	{
		std::ifstream in(path, std::ios::binary);
		std::ostringstream ss;
		ss << in.rdbuf();
		return ss.str();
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

	// uifixtures.Commit(name): snapshot the window tree, compare with the shared
	// golden, reset the windows. Returns 0 on a match, 1 otherwise.
	ScriptObject* uifixtures_Commit(ScriptObject*, ScriptObject* args)
	{
		char* name = nullptr;
		if (!ScriptTuple_GetString(args, 0, &name))
			return Script_BadArgument();

		UI::CWindowManager& manager = UI::CWindowManager::Instance();
		const std::string snapshot = ui_test::SnapshotWindowManager(manager);
		const fs::path golden = fs::path(g_goldenDir) / (std::string(name) + ".json");

		int status = 0;
		if (!fs::exists(golden))
		{
			std::printf("[FAIL] %s: missing golden %s\n", name, golden.string().c_str());
			status = 1;
		}
		else if (ReadFile(golden) != snapshot)
		{
			std::printf("[FAIL] %s: snapshot differs from %s\n", name, golden.filename().string().c_str());
			std::istringstream a(ReadFile(golden));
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
			status = 1;
		}
		else
		{
			std::printf("[PASS] %s (C# runtime)\n", name);
		}

		ResetWindows(manager);
		return Script_BuildValue("i", status);
	}

	void RegisterHostModule()
	{
		static ScriptMethodDef methods[] = {
			{"Commit", uifixtures_Commit, SCRIPT_VARARGS, nullptr},
			{nullptr, nullptr, 0, nullptr},
		};
		ScriptModule_Create("uifixtures", methods);
	}

} // namespace

int main(int argc, char** argv)
{
	if (argc < 4)
	{
		std::printf("usage: %s <dotnet host dir> <UiFixtures.dll> <golden dir>\n", argv[0]);
		return 2;
	}
	g_goldenDir = argv[3];

	CEterPackManager packManager;
	CResourceManager resourceManager;
	UI::CWindowManager windowManager;

	RegisterHostModule();

	CDotNetRuntime& runtime = CDotNetRuntime::Instance();
	std::string error;
	if (!runtime.Initialize({argv[1], ""}, &error))
	{
		std::printf("[FAIL] .NET runtime init: %s\n", error.c_str());
		return 1;
	}

	initwndMgr();

	std::vector<std::string> fixtures;
	for (const auto& entry : fs::directory_iterator(g_goldenDir))
	{
		if (entry.path().extension() == ".json")
			fixtures.push_back(entry.path().stem().string());
	}
	std::sort(fixtures.begin(), fixtures.end());
	if (fixtures.empty())
	{
		std::printf("[FAIL] no goldens in %s\n", g_goldenDir.c_str());
		return 1;
	}

	const bool ok = runtime.RunEntry(argv[2], fixtures);
	std::printf("[summary] %zu fixtures through the .NET runtime, %s\n", fixtures.size(),
				ok ? "all passed" : "FAILED");

	ResetWindows(windowManager);
	runtime.Pump();
	runtime.Shutdown();
	return ok ? 0 : 1;
}
