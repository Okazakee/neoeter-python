#include <Neoeter/Python/Host/StdAfx.h>
#include <Neoeter/Python/Bindings/StdAfx.h>
#include <Neoeter/Python/Bindings/TestroomMode.h>
#include <Neoeter/Python/Bindings/PythonWindowManager.h>
#include <Neoeter/Python/Host/PythonLauncher.h>

#include <support/PythonApiSnapshot.h>
#include <support/TestAssert.h>

#include <cstdio>
#include <cstring>
#include <vector>

// Boot the embedded Python 2.7 interpreter without a display, register
// the bindings owned by EterPythonLib and pin the exposed API surface.
// The two surfaces are pinned in fresh processes:
//   test_python_eterpythonlib_api <golden>              standalone, default off
//   test_python_eterpythonlib_api <golden> --testroom    enabled by the initializer
int main(int argc, char** argv)
{
	TEST_ASSERT_MSG(argc == 2 || argc == 3,
					"usage: test_python_eterpythonlib_api <golden> [--testroom]");
	const bool testroom = argc == 3 && std::strcmp(argv[2], "--testroom") == 0;
	TEST_ASSERT_MSG(argc == 2 || testroom,
					"unknown option (only --testroom is accepted)");

	TEST_SECTION("EterPythonLib embedded interpreter");
	// The window manager singleton backs wndMgr.Register/RunFocusLost in the
	// dispatch test below (same setup as test_eterpythonlib's main).
	UI::CWindowManager windowManager;
	CPythonLauncher launcher;
	TEST_ASSERT_MSG(launcher.Create("test.python.eterpythonlib"),
					"CPythonLauncher::Create failed");
	TEST_PASS("interpreter booted (Py_NoSiteFlag=1, no display)");

	// E07 gating: the mode is frozen by its single initializer before any
	// module registration; standalone registration defaults to OFF.
	if (testroom)
	{
		TEST_ASSERT_MSG(TestroomMode_Initialize(true),
						"TestroomMode_Initialize(true) did not enable the mode");
		TEST_ASSERT_MSG(TestroomMode_Initialize(false) && TestroomMode_IsEnabled(),
						"the testroom mode changed after it was frozen");
		TEST_PASS("testroom mode enabled and frozen by the initializer");
	}
	else
	{
		TEST_ASSERT_MSG(!TestroomMode_IsEnabled(),
						"testroom mode must default to off");
		TEST_PASS("testroom mode defaults off");
	}

	initgrp();
	initgrpImage();
	initgrpText();
	initgrpThing();
	initwndMgr();

	// The gated entry points exist only when the mode is enabled: read the real
	// wndMgr module dictionary instead of the C++ table.
	const char* gated[] = {"RunKeyDown", "RunKeyUp", "RunMouseMove",
						   "RunMouseLeftButtonDown", "RunMouseLeftButtonUp",
						   "RunFocusLost"};
	PyObject* wndMgr = PyImport_ImportModule("wndMgr");
	TEST_ASSERT_MSG(wndMgr != NULL, "wndMgr did not import");
	for (std::size_t i = 0; i < sizeof(gated) / sizeof(gated[0]); ++i)
	{
		const int present = PyObject_HasAttrString(wndMgr, gated[i]);
		if (testroom)
			TEST_ASSERT_MSG(present == 1, "testroom mode must expose wndMgr.Run*");
		else
			TEST_ASSERT_MSG(present == 0, "normal mode must not expose wndMgr.Run*");
	}
	Py_DECREF(wndMgr);
	TEST_PASS(testroom ? "wndMgr.Run* present in testroom mode"
					   : "wndMgr.Run* absent in normal mode");

	// E07 D6: the actor observation getters are gated the same way (only in
	// testroom mode; they read the engine world matrix).
	const char* gatedThing[] = {"GetPosition", "GetRotation"};
	PyObject* grpThing = PyImport_ImportModule("grpThing");
	TEST_ASSERT_MSG(grpThing != NULL, "grpThing did not import");
	for (std::size_t i = 0; i < sizeof(gatedThing) / sizeof(gatedThing[0]); ++i)
	{
		const int present = PyObject_HasAttrString(grpThing, gatedThing[i]);
		if (testroom)
			TEST_ASSERT_MSG(present == 1, "testroom mode must expose grpThing.GetPosition/GetRotation");
		else
			TEST_ASSERT_MSG(present == 0, "normal mode must not expose grpThing.GetPosition/GetRotation");
	}
	Py_DECREF(grpThing);
	TEST_PASS(testroom ? "grpThing.GetPosition/GetRotation present in testroom mode"
					   : "grpThing.GetPosition/GetRotation absent in normal mode");

	if (testroom)
	{
		// E07 D1: the gated RunFocusLost dispatch reaches the window script
		// callback through the same window-callback idiom as OnKeyUp.
		const bool runOk = launcher.RunLine(
			"import wndMgr\n"
			"class FocusWindow(object):\n"
			"    def __init__(self):\n"
			"        self.hWnd = wndMgr.Register(self, 'GAME')\n"
			"        wndMgr.Show(self.hWnd)\n"
			"        self.lost = 0\n"
			"    def OnFocusLost(self):\n"
			"        self.lost += 1\n"
			"focus_window = FocusWindow()\n"
			"wndMgr.RunFocusLost()\n"
			"focus_lost = focus_window.lost\n");
		TEST_ASSERT_MSG(runOk, "the RunFocusLost dispatch snippet failed");
		PyObject* mainDict = PyModule_GetDict(PyImport_AddModule("__main__"));
		PyObject* pyLost = PyDict_GetItemString(mainDict, "focus_lost");
		TEST_ASSERT_MSG(pyLost != NULL && PyInt_AsLong(pyLost) == 1,
						"wndMgr.RunFocusLost did not reach the window OnFocusLost callback");
		TEST_PASS("wndMgr.RunFocusLost reaches the window OnFocusLost callback");
	}

	const std::vector<const char*> modules = {
		"grp", "grpImage", "grpText", "grpThing", "wndMgr"};
	PythonApiSnapshot::Capture(testroom ? "EterPythonLib testroom" : "EterPythonLib",
							   modules, argv[1]);

	TEST_PASS("grp, grpImage, grpText, grpThing and wndMgr import");
	return 0;
}
