#include <Neoeter/Python/Bindings/StdAfx.h>
#include <Neoeter/Python/Bindings/PythonWindow.h>
#include <Neoeter/Python/Bindings/PythonSlotWindow.h>
#include <Neoeter/Python/Bindings/PythonGridSlotWindow.h>

#include "WidgetModule.h"

// Text
ScriptObject* wndTextSetMax(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	int iMax;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iMax))
		return Script_BuildException();

	((UI::CTextLine*)pWindow)->SetMax(iMax);
	return Script_BuildNone();
}
ScriptObject* wndTextSetHorizontalAlign(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	int iType;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iType))
		return Script_BuildException();

	((UI::CTextLine*)pWindow)->SetHorizontalAlign(iType);
	return Script_BuildNone();
}
ScriptObject* wndTextSetVerticalAlign(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	int iType;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iType))
		return Script_BuildException();

	((UI::CTextLine*)pWindow)->SetVerticalAlign(iType);
	return Script_BuildNone();
}
ScriptObject* wndTextSetSecret(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	int iFlag;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iFlag))
		return Script_BuildException();

	((UI::CTextLine*)pWindow)->SetSecret(iFlag);
	return Script_BuildNone();
}
ScriptObject* wndTextSetOutline(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	int iFlag;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iFlag))
		return Script_BuildException();

	((UI::CTextLine*)pWindow)->SetOutline(iFlag);
	return Script_BuildNone();
}
ScriptObject* wndTextSetFeather(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	int iFlag;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iFlag))
		return Script_BuildException();

	((UI::CTextLine*)pWindow)->SetFeather(iFlag);
	return Script_BuildNone();
}
ScriptObject* wndTextSetMultiLine(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	int iFlag;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iFlag))
		return Script_BuildException();

	((UI::CTextLine*)pWindow)->SetMultiLine(iFlag);
	return Script_BuildNone();
}
ScriptObject* wndTextSetFontName(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	char* szFontName;
	if (!ScriptTuple_GetString(poArgs, 1, &szFontName))
		return Script_BuildException();

	((UI::CTextLine*)pWindow)->SetFontName(szFontName);
	return Script_BuildNone();
}
ScriptObject* wndTextSetFontColor(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	if (2 == ScriptTuple_Size(poArgs))
	{
		int iColor;
		if (!ScriptTuple_GetInteger(poArgs, 1, &iColor))
			return Script_BuildException();
		((UI::CTextLine*)pWindow)->SetFontColor(iColor);
	}
	else if (4 == ScriptTuple_Size(poArgs))
	{
		float fr;
		if (!ScriptTuple_GetFloat(poArgs, 1, &fr))
			return Script_BuildException();
		float fg;
		if (!ScriptTuple_GetFloat(poArgs, 2, &fg))
			return Script_BuildException();
		float fb;
		if (!ScriptTuple_GetFloat(poArgs, 3, &fb))
			return Script_BuildException();
		float fa = 1.0f;

		uint8_t argb[4] =
			{
				(uint8_t)(255.0f * fb),
				(uint8_t)(255.0f * fg),
				(uint8_t)(255.0f * fr),
				(uint8_t)(255.0f * fa)};
		((UI::CTextLine*)pWindow)->SetFontColor(*((uint32_t*)argb));
	}
	else
	{
		return Script_BuildException();
	}

	return Script_BuildNone();
}
ScriptObject* wndTextSetLimitWidth(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	float fWidth;
	if (!ScriptTuple_GetFloat(poArgs, 1, &fWidth))
		return Script_BuildException();

	((UI::CTextLine*)pWindow)->SetLimitWidth(fWidth);
	return Script_BuildNone();
}
ScriptObject* wndTextSetText(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	char* szText;
	if (!ScriptTuple_GetString(poArgs, 1, &szText))
		return Script_BuildException();

	((UI::CTextLine*)pWindow)->SetText(szText);
	return Script_BuildNone();
}
ScriptObject* wndTextGetText(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	return Script_BuildValue("s", ((UI::CTextLine*)pWindow)->GetText());
}

ScriptObject* wndTextGetTextSize(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	int nWidth;
	int nHeight;

	UI::CTextLine* pkTextLine = (UI::CTextLine*)pWindow;
	pkTextLine->GetTextSize(&nWidth, &nHeight);

	return Script_BuildValue("(ii)", nWidth, nHeight);
}

ScriptObject* wndTextShowCursor(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	((UI::CTextLine*)pWindow)->ShowCursor();
	return Script_BuildNone();
}
ScriptObject* wndTextHideCursor(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	((UI::CTextLine*)pWindow)->HideCursor();
	return Script_BuildNone();
}
ScriptObject* wndTextGetCursorPosition(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	return Script_BuildValue("i", ((UI::CTextLine*)pWindow)->GetCursorPosition());
}

static ScriptMethodDef s_methods[] =
	{
		// TextLine
		{"SetMax", wndTextSetMax, SCRIPT_VARARGS, NULL},
		{"SetHorizontalAlign", wndTextSetHorizontalAlign, SCRIPT_VARARGS, NULL},
		{"SetVerticalAlign", wndTextSetVerticalAlign, SCRIPT_VARARGS, NULL},
		{"SetSecret", wndTextSetSecret, SCRIPT_VARARGS, NULL},
		{"SetOutline", wndTextSetOutline, SCRIPT_VARARGS, NULL},
		{"SetFeather", wndTextSetFeather, SCRIPT_VARARGS, NULL},
		{"SetMultiLine", wndTextSetMultiLine, SCRIPT_VARARGS, NULL},
		{"SetText", wndTextSetText, SCRIPT_VARARGS, NULL},
		{"SetFontName", wndTextSetFontName, SCRIPT_VARARGS, NULL},
		{"SetFontColor", wndTextSetFontColor, SCRIPT_VARARGS, NULL},
		{"SetLimitWidth", wndTextSetLimitWidth, SCRIPT_VARARGS, NULL},
		{"GetText", wndTextGetText, SCRIPT_VARARGS, NULL},
		{"GetTextSize", wndTextGetTextSize, SCRIPT_VARARGS, NULL},
		{"ShowCursor", wndTextShowCursor, SCRIPT_VARARGS, NULL},
		{"HideCursor", wndTextHideCursor, SCRIPT_VARARGS, NULL},
		{"GetCursorPosition", wndTextGetCursorPosition, SCRIPT_VARARGS, NULL},

		{NULL, NULL, 0, NULL},
};

const ScriptMethodDef* TextLineModuleMethods(uint32_t* puCount)
{
	*puCount = sizeof(s_methods) / sizeof(s_methods[0]) - 1;
	return s_methods;
}
