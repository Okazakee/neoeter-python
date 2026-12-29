#include <Neoeter/Python/Bindings/StdAfx.h>
#include <Neoeter/Python/Bindings/PythonWindow.h>
#include <Neoeter/Python/Bindings/PythonSlotWindow.h>
#include <Neoeter/Python/Bindings/PythonGridSlotWindow.h>

#include "WidgetModule.h"

ScriptObject* wndNumberSetNumber(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	char* szNumber;
	if (!ScriptTuple_GetString(poArgs, 1, &szNumber))
		return Script_BuildException();

	((UI::CNumberLine*)pWindow)->SetNumber(szNumber);

	return Script_BuildNone();
}

ScriptObject* wndNumberSetNumberHorizontalAlignCenter(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	((UI::CNumberLine*)pWindow)->SetHorizontalAlign(UI::CWindow::HORIZONTAL_ALIGN_CENTER);

	return Script_BuildNone();
}

ScriptObject* wndNumberSetNumberHorizontalAlignRight(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	((UI::CNumberLine*)pWindow)->SetHorizontalAlign(UI::CWindow::HORIZONTAL_ALIGN_RIGHT);

	return Script_BuildNone();
}

ScriptObject* wndNumberSetPath(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	char* szPath;
	if (!ScriptTuple_GetString(poArgs, 1, &szPath))
		return Script_BuildException();

	((UI::CNumberLine*)pWindow)->SetPath(szPath);

	return Script_BuildNone();
}

static ScriptMethodDef s_methods[] =
	{
		// NumberLine
		{"SetNumber", wndNumberSetNumber, SCRIPT_VARARGS, NULL},
		{"SetNumberHorizontalAlignCenter", wndNumberSetNumberHorizontalAlignCenter, SCRIPT_VARARGS, NULL},
		{"SetNumberHorizontalAlignRight", wndNumberSetNumberHorizontalAlignRight, SCRIPT_VARARGS, NULL},
		{"SetPath", wndNumberSetPath, SCRIPT_VARARGS, NULL},

		{NULL, NULL, 0, NULL},
};

const ScriptMethodDef* NumberLineModuleMethods(uint32_t* puCount)
{
	*puCount = sizeof(s_methods) / sizeof(s_methods[0]) - 1;
	return s_methods;
}
