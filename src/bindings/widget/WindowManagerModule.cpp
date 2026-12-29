#include <Neoeter/Python/Bindings/StdAfx.h>
#include <Neoeter/Python/Bindings/PythonWindow.h>
#include <Neoeter/Python/Bindings/PythonSlotWindow.h>
#include <Neoeter/Python/Bindings/PythonGridSlotWindow.h>
#include <Neoeter/Python/Bindings/TestroomMode.h>

#include "WidgetModule.h"

#include <vector>

ScriptObject* wndMgrGetAspect(ScriptObject* poSelf, ScriptObject* poArgs)
{
	return Script_BuildValue("f", UI::CWindowManager::Instance().GetAspect());
}

ScriptObject* wndMgrOnceIgnoreMouseLeftButtonUpEvent(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindowManager::Instance().OnceIgnoreMouseLeftButtonUpEvent();
	return Script_BuildNone();
}

ScriptObject* wndMgrSetMouseHandler(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* poHandler;
	if (!ScriptTuple_GetObject(poArgs, 0, &poHandler))
		return Script_BuildException();

	UI::CWindowManager::Instance().SetMouseHandler(poHandler);
	return Script_BuildNone();
}

/////////////////////////////////////////////////////////////////////////////////////////////////

ScriptObject* wndMgrAttachIcon(ScriptObject* poSelf, ScriptObject* poArgs)
{
	int iType;
	if (!ScriptTuple_GetInteger(poArgs, 0, &iType))
		return Script_BuildException();
	int iIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iIndex))
		return Script_BuildException();
	int iSlotNumber;
	if (!ScriptTuple_GetInteger(poArgs, 2, &iSlotNumber))
		return Script_BuildException();
	int iWidth;
	if (!ScriptTuple_GetInteger(poArgs, 3, &iWidth))
		return Script_BuildException();
	int iHeight;
	if (!ScriptTuple_GetInteger(poArgs, 4, &iHeight))
		return Script_BuildException();

	UI::CWindowManager::Instance().AttachIcon(iType, iIndex, iSlotNumber, iWidth, iHeight);
	return Script_BuildNone();
}

ScriptObject* wndMgrDeattachIcon(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindowManager::Instance().DeattachIcon();
	return Script_BuildNone();
}

ScriptObject* wndMgrSetAttachingFlag(ScriptObject* poSelf, ScriptObject* poArgs)
{
	int32_t bFlag;
	if (!ScriptTuple_GetInteger(poArgs, 0, &bFlag))
		return Script_BuildException();

	UI::CWindowManager::Instance().SetAttachingFlag(bFlag);
	return Script_BuildNone();
}

extern int32_t g_bOutlineBoxEnable;
extern int32_t g_bShowOverInWindowName;

ScriptObject* wndMgrSetOutlineFlag(ScriptObject* poSelf, ScriptObject* poArgs)
{
	int iFlag;
	if (!ScriptTuple_GetInteger(poArgs, 0, &iFlag))
		return Script_BuildException();

	g_bOutlineBoxEnable = iFlag;

	return Script_BuildNone();
}

ScriptObject* wndMgrShowOverInWindowName(ScriptObject* poSelf, ScriptObject* poArgs)
{
	int iFlag;
	if (!ScriptTuple_GetInteger(poArgs, 0, &iFlag))
		return Script_BuildException();

	g_bShowOverInWindowName = iFlag;

	return Script_BuildNone();
}

ScriptObject* wndMgrGetHyperlink(ScriptObject* poSelf, ScriptObject* poArgs)
{
	char retBuf[1024];
	int retLen = CGraphicTextInstance::Hyperlink_GetText(retBuf, sizeof(retBuf) - 1);
	retBuf[retLen] = '\0';

	return Script_BuildValue("s#", retBuf, retLen);
}

ScriptObject* wndMgrGetScreenWidth(ScriptObject* poSelf, ScriptObject* poArgs)
{
	return Script_BuildValue("i", UI::CWindowManager::Instance().GetScreenWidth());
}

ScriptObject* wndMgrGetScreenHeight(ScriptObject* poSelf, ScriptObject* poArgs)
{
	return Script_BuildValue("i", UI::CWindowManager::Instance().GetScreenHeight());
}

ScriptObject* wndMgrSetScreenSize(ScriptObject* poSelf, ScriptObject* poArgs)
{
	int width;
	if (!ScriptTuple_GetInteger(poArgs, 0, &width))
		return Script_BuildException();
	int height;
	if (!ScriptTuple_GetInteger(poArgs, 1, &height))
		return Script_BuildException();

	UI::CWindowManager::Instance().SetScreenSize(width, height);
	return Script_BuildNone();
}

// E07 D1: focus-loss notification through the same gated dispatch: the client
// calls this on OS focus loss so a script-held drag/state is released.
ScriptObject* wndMgrRunFocusLost(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindowManager::Instance().RunFocusLost();
	return Script_BuildNone();
}

// Scripted input: forward synthetic events through the window manager's own
// dispatch (CPythonApplication::OnKeyDown / OnMouseLeftButtonDown call these
// on the platform input path).  Deterministic tests drive the real
// window -> handler chain without a keyboard or a pointer.
ScriptObject* wndMgrRunKeyDown(ScriptObject* poSelf, ScriptObject* poArgs)
{
	int vkey;
	if (!ScriptTuple_GetInteger(poArgs, 0, &vkey))
		return Script_BuildException();

	UI::CWindowManager::Instance().RunKeyDown(vkey);
	return Script_BuildNone();
}

ScriptObject* wndMgrRunKeyUp(ScriptObject* poSelf, ScriptObject* poArgs)
{
	int vkey;
	if (!ScriptTuple_GetInteger(poArgs, 0, &vkey))
		return Script_BuildException();

	UI::CWindowManager::Instance().RunKeyUp(vkey);
	return Script_BuildNone();
}

ScriptObject* wndMgrRunMouseMove(ScriptObject* poSelf, ScriptObject* poArgs)
{
	int x;
	if (!ScriptTuple_GetInteger(poArgs, 0, &x))
		return Script_BuildException();
	int y;
	if (!ScriptTuple_GetInteger(poArgs, 1, &y))
		return Script_BuildException();

	UI::CWindowManager::Instance().RunMouseMove(x, y);
	return Script_BuildNone();
}

ScriptObject* wndMgrRunMouseLeftButtonDown(ScriptObject* poSelf, ScriptObject* poArgs)
{
	int x;
	if (!ScriptTuple_GetInteger(poArgs, 0, &x))
		return Script_BuildException();
	int y;
	if (!ScriptTuple_GetInteger(poArgs, 1, &y))
		return Script_BuildException();

	UI::CWindowManager::Instance().RunMouseLeftButtonDown(x, y);
	return Script_BuildNone();
}

ScriptObject* wndMgrRunMouseLeftButtonUp(ScriptObject* poSelf, ScriptObject* poArgs)
{
	int x;
	if (!ScriptTuple_GetInteger(poArgs, 0, &x))
		return Script_BuildException();
	int y;
	if (!ScriptTuple_GetInteger(poArgs, 1, &y))
		return Script_BuildException();

	UI::CWindowManager::Instance().RunMouseLeftButtonUp(x, y);
	return Script_BuildNone();
}

// Always registered, in normal and testroom mode alike.
static ScriptMethodDef s_methods[] =
	{
		// WindowManager
		{"SetMouseHandler", wndMgrSetMouseHandler, SCRIPT_VARARGS, NULL},
		{"SetScreenSize", wndMgrSetScreenSize, SCRIPT_VARARGS, NULL},
		{"GetScreenWidth", wndMgrGetScreenWidth, SCRIPT_VARARGS, NULL},
		{"GetScreenHeight", wndMgrGetScreenHeight, SCRIPT_VARARGS, NULL},
		{"AttachIcon", wndMgrAttachIcon, SCRIPT_VARARGS, NULL},
		{"DeattachIcon", wndMgrDeattachIcon, SCRIPT_VARARGS, NULL},
		{"SetAttachingFlag", wndMgrSetAttachingFlag, SCRIPT_VARARGS, NULL},
		{"GetAspect", wndMgrGetAspect, SCRIPT_VARARGS, NULL},
		{"GetHyperlink", wndMgrGetHyperlink, SCRIPT_VARARGS, NULL},
		{"OnceIgnoreMouseLeftButtonUpEvent", wndMgrOnceIgnoreMouseLeftButtonUpEvent, SCRIPT_VARARGS, NULL},
		// For Debug
		{"SetOutlineFlag", wndMgrSetOutlineFlag, SCRIPT_VARARGS, NULL},
		{"ShowOverInWindowName", wndMgrShowOverInWindowName, SCRIPT_VARARGS, NULL},

		{NULL, NULL, 0, NULL},
};

// E07 gating: scripted input dispatch exists only in testroom mode (the mode
// was frozen on through TestroomMode_Initialize before this registration).
static ScriptMethodDef s_testroomMethods[] =
	{
		// Scripted input (deterministic input tests, same dispatch as the platform path)
		{"RunFocusLost", wndMgrRunFocusLost, SCRIPT_VARARGS, NULL},
		{"RunKeyDown", wndMgrRunKeyDown, SCRIPT_VARARGS, NULL},
		{"RunKeyUp", wndMgrRunKeyUp, SCRIPT_VARARGS, NULL},
		{"RunMouseMove", wndMgrRunMouseMove, SCRIPT_VARARGS, NULL},
		{"RunMouseLeftButtonDown", wndMgrRunMouseLeftButtonDown, SCRIPT_VARARGS, NULL},
		{"RunMouseLeftButtonUp", wndMgrRunMouseLeftButtonUp, SCRIPT_VARARGS, NULL},

		{NULL, NULL, 0, NULL},
};

const ScriptMethodDef* WindowManagerModuleMethods(uint32_t* puCount)
{
	const uint32_t baseCount = sizeof(s_methods) / sizeof(s_methods[0]) - 1;
	if (!TestroomMode_IsEnabled())
	{
		*puCount = baseCount;
		return s_methods;
	}

	// The frozen mode cannot change after startup, so the merged table is built
	// once and stays alive for the module dictionary.
	static std::vector<ScriptMethodDef> s_enabledMethods;
	if (s_enabledMethods.empty())
	{
		const uint32_t testroomCount = sizeof(s_testroomMethods) / sizeof(s_testroomMethods[0]) - 1;
		s_enabledMethods.assign(s_methods, s_methods + baseCount);
		s_enabledMethods.insert(s_enabledMethods.end(), s_testroomMethods, s_testroomMethods + testroomCount);
		ScriptMethodDef terminator = {NULL, NULL, 0, NULL};
		s_enabledMethods.push_back(terminator);
	}

	*puCount = static_cast<uint32_t>(s_enabledMethods.size()) - 1;
	return s_enabledMethods.data();
}
