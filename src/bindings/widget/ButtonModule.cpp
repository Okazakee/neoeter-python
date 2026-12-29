#include <Neoeter/Python/Bindings/StdAfx.h>
#include <Neoeter/Python/Bindings/PythonWindow.h>
#include <Neoeter/Python/Bindings/PythonSlotWindow.h>
#include <Neoeter/Python/Bindings/PythonGridSlotWindow.h>

#include "WidgetModule.h"

ScriptObject* wndButtonSetUpVisual(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	char* szFileName;
	if (!ScriptTuple_GetString(poArgs, 1, &szFileName))
		return Script_BuildException();

	((UI::CButton*)pWindow)->SetUpVisual(szFileName);

	return Script_BuildNone();
}
ScriptObject* wndButtonSetOverVisual(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	char* szFileName;
	if (!ScriptTuple_GetString(poArgs, 1, &szFileName))
		return Script_BuildException();

	((UI::CButton*)pWindow)->SetOverVisual(szFileName);

	return Script_BuildNone();
}
ScriptObject* wndButtonSetDownVisual(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	char* szFileName;
	if (!ScriptTuple_GetString(poArgs, 1, &szFileName))
		return Script_BuildException();

	((UI::CButton*)pWindow)->SetDownVisual(szFileName);

	return Script_BuildNone();
}
ScriptObject* wndButtonSetDisableVisual(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	char* szFileName;
	if (!ScriptTuple_GetString(poArgs, 1, &szFileName))
		return Script_BuildException();

	((UI::CButton*)pWindow)->SetDisableVisual(szFileName);

	return Script_BuildNone();
}
ScriptObject* wndButtonGetUpVisualFileName(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	return Script_BuildValue("s", ((UI::CButton*)pWindow)->GetUpVisualFileName());
}
ScriptObject* wndButtonGetOverVisualFileName(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	return Script_BuildValue("s", ((UI::CButton*)pWindow)->GetOverVisualFileName());
}
ScriptObject* wndButtonGetDownVisualFileName(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	return Script_BuildValue("s", ((UI::CButton*)pWindow)->GetDownVisualFileName());
}
ScriptObject* wndButtonFlash(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	((UI::CButton*)pWindow)->Flash();

	return Script_BuildNone();
}
ScriptObject* wndButtonEnable(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	((UI::CButton*)pWindow)->Enable();

	return Script_BuildNone();
}
ScriptObject* wndButtonDisable(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	((UI::CButton*)pWindow)->Disable();

	return Script_BuildNone();
}
ScriptObject* wndButtonDown(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	((UI::CButton*)pWindow)->Down();

	return Script_BuildNone();
}
ScriptObject* wndButtonSetUp(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	((UI::CButton*)pWindow)->SetUp();

	return Script_BuildNone();
}
ScriptObject* wndButtonSetRestrictMovementArea(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	int ix;
	if (!ScriptTuple_GetInteger(poArgs, 1, &ix))
		return Script_BuildException();
	int iy;
	if (!ScriptTuple_GetInteger(poArgs, 2, &iy))
		return Script_BuildException();
	int iwidth;
	if (!ScriptTuple_GetInteger(poArgs, 3, &iwidth))
		return Script_BuildException();
	int iheight;
	if (!ScriptTuple_GetInteger(poArgs, 4, &iheight))
		return Script_BuildException();

	((UI::CDragButton*)pWindow)->SetRestrictMovementArea(ix, iy, iwidth, iheight);

	return Script_BuildNone();
}

ScriptObject* wndButtonIsDown(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	return Script_BuildValue("i", ((UI::CButton*)pWindow)->IsPressed());
}

static ScriptMethodDef s_methods[] =
	{
		// Button
		{"SetUpVisual", wndButtonSetUpVisual, SCRIPT_VARARGS, NULL},
		{"SetOverVisual", wndButtonSetOverVisual, SCRIPT_VARARGS, NULL},
		{"SetDownVisual", wndButtonSetDownVisual, SCRIPT_VARARGS, NULL},
		{"SetDisableVisual", wndButtonSetDisableVisual, SCRIPT_VARARGS, NULL},
		{"GetUpVisualFileName", wndButtonGetUpVisualFileName, SCRIPT_VARARGS, NULL},
		{"GetOverVisualFileName", wndButtonGetOverVisualFileName, SCRIPT_VARARGS, NULL},
		{"GetDownVisualFileName", wndButtonGetDownVisualFileName, SCRIPT_VARARGS, NULL},
		{"Flash", wndButtonFlash, SCRIPT_VARARGS, NULL},
		{"Enable", wndButtonEnable, SCRIPT_VARARGS, NULL},
		{"Disable", wndButtonDisable, SCRIPT_VARARGS, NULL},
		{"Down", wndButtonDown, SCRIPT_VARARGS, NULL},
		{"SetUp", wndButtonSetUp, SCRIPT_VARARGS, NULL},
		{"IsDown", wndButtonIsDown, SCRIPT_VARARGS, NULL},
		// DragButton
		{"SetRestrictMovementArea", wndButtonSetRestrictMovementArea, SCRIPT_VARARGS, NULL},

		{NULL, NULL, 0, NULL},
};

const ScriptMethodDef* ButtonModuleMethods(uint32_t* puCount)
{
	*puCount = sizeof(s_methods) / sizeof(s_methods[0]) - 1;
	return s_methods;
}
