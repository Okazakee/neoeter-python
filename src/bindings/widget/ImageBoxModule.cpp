#include <Neoeter/Python/Bindings/StdAfx.h>
#include <Neoeter/Python/Bindings/PythonWindow.h>
#include <Neoeter/Python/Bindings/PythonSlotWindow.h>
#include <Neoeter/Python/Bindings/PythonGridSlotWindow.h>

#include "WidgetModule.h"

ScriptObject* wndMarkBox_SetImageFilename(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	char* szFileName;
	if (!ScriptTuple_GetString(poArgs, 1, &szFileName))
		return Script_BuildException();

	((UI::CMarkBox*)pWindow)->LoadImage(szFileName);
	return Script_BuildNone();
}

ScriptObject* wndMarkBox_SetImage(ScriptObject* poSelf, ScriptObject* poArgs)
{
	// 아무것도 하지 않음
	return Script_BuildNone();
}

ScriptObject* wndMarkBox_Load(ScriptObject* poSelf, ScriptObject* poArgs)
{
	// 아무것도 하지 않음
	return Script_BuildNone();
}

ScriptObject* wndMarkBox_SetIndex(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	int nIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &nIndex))
		return Script_BuildException();

	((UI::CMarkBox*)pWindow)->SetIndex(nIndex);
	return Script_BuildNone();
}

ScriptObject* wndMarkBox_SetScale(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	float fScale;
	if (!ScriptTuple_GetFloat(poArgs, 1, &fScale))
		return Script_BuildException();

	((UI::CMarkBox*)pWindow)->SetScale(fScale);
	return Script_BuildNone();
}

ScriptObject* wndMarkBox_SetDiffuseColor(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	float fr;
	if (!ScriptTuple_GetFloat(poArgs, 1, &fr))
		return Script_BuildException();
	float fg;
	if (!ScriptTuple_GetFloat(poArgs, 2, &fg))
		return Script_BuildException();
	float fb;
	if (!ScriptTuple_GetFloat(poArgs, 3, &fb))
		return Script_BuildException();
	float fa;
	if (!ScriptTuple_GetFloat(poArgs, 4, &fa))
		return Script_BuildException();

	((UI::CMarkBox*)pWindow)->SetDiffuseColor(fr, fg, fb, fa);

	return Script_BuildNone();
}

ScriptObject* wndImageLoadImage(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	char* szFileName;
	if (!ScriptTuple_GetString(poArgs, 1, &szFileName))
		return Script_BuildException();

	if (!((UI::CImageBox*)pWindow)->LoadImage(szFileName))
		return Script_BuildException("Failed to load image (filename: %s)", szFileName);

	return Script_BuildNone();
}

ScriptObject* wndImageSetDiffuseColor(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	float fr;
	if (!ScriptTuple_GetFloat(poArgs, 1, &fr))
		return Script_BuildException();
	float fg;
	if (!ScriptTuple_GetFloat(poArgs, 2, &fg))
		return Script_BuildException();
	float fb;
	if (!ScriptTuple_GetFloat(poArgs, 3, &fb))
		return Script_BuildException();
	float fa;
	if (!ScriptTuple_GetFloat(poArgs, 4, &fa))
		return Script_BuildException();

	((UI::CImageBox*)pWindow)->SetDiffuseColor(fr, fg, fb, fa);

	return Script_BuildNone();
}

ScriptObject* wndImageGetWidth(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	return Script_BuildValue("i", ((UI::CImageBox*)pWindow)->GetWidth());
}

ScriptObject* wndImageGetHeight(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	return Script_BuildValue("i", ((UI::CImageBox*)pWindow)->GetHeight());
}

ScriptObject* wndImageSetScale(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	float fx;
	if (!ScriptTuple_GetFloat(poArgs, 1, &fx))
		return Script_BuildException();
	float fy;
	if (!ScriptTuple_GetFloat(poArgs, 2, &fy))
		return Script_BuildException();

	((UI::CExpandedImageBox*)pWindow)->SetScale(fx, fy);

	return Script_BuildNone();
}
ScriptObject* wndImageSetOrigin(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	float fx;
	if (!ScriptTuple_GetFloat(poArgs, 1, &fx))
		return Script_BuildException();
	float fy;
	if (!ScriptTuple_GetFloat(poArgs, 2, &fy))
		return Script_BuildException();

	((UI::CExpandedImageBox*)pWindow)->SetOrigin(fx, fy);

	return Script_BuildNone();
}
ScriptObject* wndImageSetRotation(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	float fRotation;
	if (!ScriptTuple_GetFloat(poArgs, 1, &fRotation))
		return Script_BuildException();

	((UI::CExpandedImageBox*)pWindow)->SetRotation(fRotation);

	return Script_BuildNone();
}
ScriptObject* wndImageSetRenderingRect(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	float fLeft;
	if (!ScriptTuple_GetFloat(poArgs, 1, &fLeft))
		return Script_BuildException();
	float fTop;
	if (!ScriptTuple_GetFloat(poArgs, 2, &fTop))
		return Script_BuildException();
	float fRight;
	if (!ScriptTuple_GetFloat(poArgs, 3, &fRight))
		return Script_BuildException();
	float fBottom;
	if (!ScriptTuple_GetFloat(poArgs, 4, &fBottom))
		return Script_BuildException();

	if (pWindow->IsType(UI::CExpandedImageBox::Type()))
		((UI::CExpandedImageBox*)pWindow)->SetRenderingRect(fLeft, fTop, fRight, fBottom);
	else if (pWindow->IsType(UI::CAniImageBox::Type()))
		((UI::CAniImageBox*)pWindow)->SetRenderingRect(fLeft, fTop, fRight, fBottom);

	return Script_BuildNone();
}
ScriptObject* wndImageSetRenderingMode(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	int iMode;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iMode))
		return Script_BuildException();

	if (pWindow->IsType(UI::CExpandedImageBox::Type()))
		((UI::CExpandedImageBox*)pWindow)->SetRenderingMode(iMode);

	return Script_BuildNone();
}
ScriptObject* wndImageSetDelay(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	float fDelay;
	if (!ScriptTuple_GetFloat(poArgs, 1, &fDelay))
		return Script_BuildException();

	((UI::CAniImageBox*)pWindow)->SetDelay(fDelay);

	return Script_BuildNone();
}
ScriptObject* wndImageAppendImage(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	char* szFileName;
	if (!ScriptTuple_GetString(poArgs, 1, &szFileName))
		return Script_BuildException();

	((UI::CAniImageBox*)pWindow)->AppendImage(szFileName);

	return Script_BuildNone();
}

static ScriptMethodDef s_methods[] =
	{
		// ImageBox
		{"MarkBox_SetImage", wndMarkBox_SetImage, SCRIPT_VARARGS, NULL},
		{"MarkBox_SetImageFilename", wndMarkBox_SetImageFilename, SCRIPT_VARARGS, NULL},
		{"MarkBox_Load", wndMarkBox_Load, SCRIPT_VARARGS, NULL},
		{"MarkBox_SetIndex", wndMarkBox_SetIndex, SCRIPT_VARARGS, NULL},
		{"MarkBox_SetScale", wndMarkBox_SetScale, SCRIPT_VARARGS, NULL},
		{"MarkBox_SetDiffuseColor", wndMarkBox_SetDiffuseColor, SCRIPT_VARARGS, NULL},
		{"LoadImage", wndImageLoadImage, SCRIPT_VARARGS, NULL},
		{"SetDiffuseColor", wndImageSetDiffuseColor, SCRIPT_VARARGS, NULL},
		{"GetWidth", wndImageGetWidth, SCRIPT_VARARGS, NULL},
		{"GetHeight", wndImageGetHeight, SCRIPT_VARARGS, NULL},
		// ExpandedImageBox
		{"SetScale", wndImageSetScale, SCRIPT_VARARGS, NULL},
		{"SetOrigin", wndImageSetOrigin, SCRIPT_VARARGS, NULL},
		{"SetRotation", wndImageSetRotation, SCRIPT_VARARGS, NULL},
		{"SetRenderingRect", wndImageSetRenderingRect, SCRIPT_VARARGS, NULL},
		{"SetRenderingMode", wndImageSetRenderingMode, SCRIPT_VARARGS, NULL},
		// AniImageBox
		{"SetDelay", wndImageSetDelay, SCRIPT_VARARGS, NULL},
		{"AppendImage", wndImageAppendImage, SCRIPT_VARARGS, NULL},

		{NULL, NULL, 0, NULL},
};

const ScriptMethodDef* ImageBoxModuleMethods(uint32_t* puCount)
{
	*puCount = sizeof(s_methods) / sizeof(s_methods[0]) - 1;
	return s_methods;
}
