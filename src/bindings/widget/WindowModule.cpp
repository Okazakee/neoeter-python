#include <Neoeter/Python/Bindings/StdAfx.h>
#include <Neoeter/Python/Bindings/PythonWindow.h>
#include <Neoeter/Python/Bindings/PythonSlotWindow.h>
#include <Neoeter/Python/Bindings/PythonGridSlotWindow.h>

#include "WidgetModule.h"

///// Register /////
// Window
ScriptObject* wndMgrRegister(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* po;
	if (!ScriptTuple_GetObject(poArgs, 0, &po))
		return Script_BuildException();
	char* szLayer;
	if (!ScriptTuple_GetString(poArgs, 1, &szLayer))
		return Script_BuildException();

	UI::CWindowManager& kWndMgr = UI::CWindowManager::Instance();
	UI::CWindow* pWindow = kWndMgr.RegisterWindow(po, szLayer);
	if (!pWindow)
		return Script_BuildException();

	return Script_BuildHandle(pWindow);
}

// SlotWindow
ScriptObject* wndMgrRegisterSlotWindow(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* po;
	if (!ScriptTuple_GetObject(poArgs, 0, &po))
		return Script_BuildException();
	char* szLayer;
	if (!ScriptTuple_GetString(poArgs, 1, &szLayer))
		return Script_BuildException();

	UI::CWindow* pWindow = UI::CWindowManager::Instance().RegisterSlotWindow(po, szLayer);
	return Script_BuildHandle(pWindow);
}

// GridSlotWindow
ScriptObject* wndMgrRegisterGridSlotWindow(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* po;
	if (!ScriptTuple_GetObject(poArgs, 0, &po))
		return Script_BuildException();
	char* szLayer;
	if (!ScriptTuple_GetString(poArgs, 1, &szLayer))
		return Script_BuildException();

	UI::CWindow* pWindow = UI::CWindowManager::Instance().RegisterGridSlotWindow(po, szLayer);
	return Script_BuildHandle(pWindow);
}

// TextLine
ScriptObject* wndMgrRegisterTextLine(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* po;
	if (!ScriptTuple_GetObject(poArgs, 0, &po))
		return Script_BuildException();
	char* szLayer;
	if (!ScriptTuple_GetString(poArgs, 1, &szLayer))
		return Script_BuildException();

	UI::CWindow* pWindow = UI::CWindowManager::Instance().RegisterTextLine(po, szLayer);
	return Script_BuildHandle(pWindow);
}

// MarkBox
ScriptObject* wndMgrRegisterMarkBox(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* po;
	if (!ScriptTuple_GetObject(poArgs, 0, &po))
		return Script_BuildException();
	char* szLayer;
	if (!ScriptTuple_GetString(poArgs, 1, &szLayer))
		return Script_BuildException();

	UI::CWindow* pWindow = UI::CWindowManager::Instance().RegisterMarkBox(po, szLayer);
	return Script_BuildHandle(pWindow);
}

// ImageBox
ScriptObject* wndMgrRegisterImageBox(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* po;
	if (!ScriptTuple_GetObject(poArgs, 0, &po))
		return Script_BuildException();
	char* szLayer;
	if (!ScriptTuple_GetString(poArgs, 1, &szLayer))
		return Script_BuildException();

	UI::CWindow* pWindow = UI::CWindowManager::Instance().RegisterImageBox(po, szLayer);
	return Script_BuildHandle(pWindow);
}

// ExpandedImageBox
ScriptObject* wndMgrRegisterExpandedImageBox(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* po;
	if (!ScriptTuple_GetObject(poArgs, 0, &po))
		return Script_BuildException();
	char* szLayer;
	if (!ScriptTuple_GetString(poArgs, 1, &szLayer))
		return Script_BuildException();

	UI::CWindow* pWindow = UI::CWindowManager::Instance().RegisterExpandedImageBox(po, szLayer);
	return Script_BuildHandle(pWindow);
}

// AniImageBox
ScriptObject* wndMgrRegisterAniImageBox(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* po;
	if (!ScriptTuple_GetObject(poArgs, 0, &po))
		return Script_BuildException();
	char* szLayer;
	if (!ScriptTuple_GetString(poArgs, 1, &szLayer))
		return Script_BuildException();

	UI::CWindow* pWindow = UI::CWindowManager::Instance().RegisterAniImageBox(po, szLayer);
	return Script_BuildHandle(pWindow);
}

// RegisterButton
ScriptObject* wndMgrRegisterButton(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* po;
	if (!ScriptTuple_GetObject(poArgs, 0, &po))
		return Script_BuildException();
	char* szLayer;
	if (!ScriptTuple_GetString(poArgs, 1, &szLayer))
		return Script_BuildException();

	UI::CWindow* pWindow = UI::CWindowManager::Instance().RegisterButton(po, szLayer);
	return Script_BuildHandle(pWindow);
}

// RadioButton
ScriptObject* wndMgrRegisterRadioButton(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* po;
	if (!ScriptTuple_GetObject(poArgs, 0, &po))
		return Script_BuildException();
	char* szLayer;
	if (!ScriptTuple_GetString(poArgs, 1, &szLayer))
		return Script_BuildException();

	UI::CWindow* pWindow = UI::CWindowManager::Instance().RegisterRadioButton(po, szLayer);
	return Script_BuildHandle(pWindow);
}

// ToggleButton
ScriptObject* wndMgrRegisterToggleButton(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* po;
	if (!ScriptTuple_GetObject(poArgs, 0, &po))
		return Script_BuildException();
	char* szLayer;
	if (!ScriptTuple_GetString(poArgs, 1, &szLayer))
		return Script_BuildException();

	UI::CWindow* pWindow = UI::CWindowManager::Instance().RegisterToggleButton(po, szLayer);
	return Script_BuildHandle(pWindow);
}

// DragButton
ScriptObject* wndMgrRegisterDragButton(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* po;
	if (!ScriptTuple_GetObject(poArgs, 0, &po))
		return Script_BuildException();
	char* szLayer;
	if (!ScriptTuple_GetString(poArgs, 1, &szLayer))
		return Script_BuildException();

	UI::CWindow* pWindow = UI::CWindowManager::Instance().RegisterDragButton(po, szLayer);
	return Script_BuildHandle(pWindow);
}

// Box
ScriptObject* wndMgrRegisterBox(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* po;
	if (!ScriptTuple_GetObject(poArgs, 0, &po))
		return Script_BuildException();
	char* szLayer;
	if (!ScriptTuple_GetString(poArgs, 1, &szLayer))
		return Script_BuildException();

	UI::CWindow* pWindow = UI::CWindowManager::Instance().RegisterBox(po, szLayer);
	return Script_BuildHandle(pWindow);
}

// Bar
ScriptObject* wndMgrRegisterBar(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* po;
	if (!ScriptTuple_GetObject(poArgs, 0, &po))
		return Script_BuildException();
	char* szLayer;
	if (!ScriptTuple_GetString(poArgs, 1, &szLayer))
		return Script_BuildException();

	UI::CWindow* pWindow = UI::CWindowManager::Instance().RegisterBar(po, szLayer);
	return Script_BuildHandle(pWindow);
}

// Line
ScriptObject* wndMgrRegisterLine(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* po;
	if (!ScriptTuple_GetObject(poArgs, 0, &po))
		return Script_BuildException();
	char* szLayer;
	if (!ScriptTuple_GetString(poArgs, 1, &szLayer))
		return Script_BuildException();

	UI::CWindow* pWindow = UI::CWindowManager::Instance().RegisterLine(po, szLayer);
	return Script_BuildHandle(pWindow);
}

// Slot
ScriptObject* wndMgrRegisterBar3D(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* po;
	if (!ScriptTuple_GetObject(poArgs, 0, &po))
		return Script_BuildException();
	char* szLayer;
	if (!ScriptTuple_GetString(poArgs, 1, &szLayer))
		return Script_BuildException();

	UI::CWindow* pWindow = UI::CWindowManager::Instance().RegisterBar3D(po, szLayer);
	return Script_BuildHandle(pWindow);
}

// NumberLine
ScriptObject* wndMgrRegisterNumberLine(ScriptObject* poSelf, ScriptObject* poArgs)
{
	ScriptObject* po;
	if (!ScriptTuple_GetObject(poArgs, 0, &po))
		return Script_BuildException();
	char* szLayer;
	if (!ScriptTuple_GetString(poArgs, 1, &szLayer))
		return Script_BuildException();

	UI::CWindow* pWindow = UI::CWindowManager::Instance().RegisterNumberLine(po, szLayer);
	return Script_BuildHandle(pWindow);
}
///// Register /////
/////////////////////////////////////////////////////////////////////////////////////////////////

ScriptObject* wndMgrDestroy(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	UI::CWindowManager::Instance().DestroyWindow(pWin);
	return Script_BuildNone();
}

ScriptObject* wndMgrIsFocus(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	return Script_BuildValue("i", pWindow == UI::CWindowManager::Instance().GetActivateWindow());
}

ScriptObject* wndMgrSetFocus(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	UI::CWindowManager::Instance().ActivateWindow(pWin);
	return Script_BuildNone();
}

ScriptObject* wndMgrKillFocus(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (ScriptTuple_GetWindow(poArgs, 0, &pWin))
	{
		if (pWin == UI::CWindowManager::Instance().GetActivateWindow())
		{
			UI::CWindowManager::Instance().DeactivateWindow();
		}
	}
	else
	{
		UI::CWindowManager::Instance().DeactivateWindow();
	}

	return Script_BuildNone();
}

ScriptObject* wndMgrLock(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	UI::CWindowManager::Instance().LockWindow(pWin);
	return Script_BuildNone();
}

ScriptObject* wndMgrUnlock(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindowManager::Instance().UnlockWindow();
	return Script_BuildNone();
}

ScriptObject* wndMgrSetName(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();
	char* szName;
	if (!ScriptTuple_GetString(poArgs, 1, &szName))
		return Script_BuildException();

	pWin->SetName(szName);
	return Script_BuildNone();
}

ScriptObject* wndMgrSetTop(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	UI::CWindowManager::Instance().SetTop(pWin);
	return Script_BuildNone();
}

ScriptObject* wndMgrShow(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	pWin->Show();
	return Script_BuildNone();
}

ScriptObject* wndMgrHide(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	pWin->Hide();
	return Script_BuildNone();
}

ScriptObject* wndMgrIsShow(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	return Script_BuildValue("i", pWin->IsShow());
}

ScriptObject* wndMgrIsRTL(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	return Script_BuildValue("i", pWin->IsFlag(UI::CWindow::FLAG_RTL));
}

ScriptObject* wndMgrSetParent(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();
	UI::CWindow* pParentWin;
	if (!ScriptTuple_GetWindow(poArgs, 1, &pParentWin))
		return Script_BuildException();

	UI::CWindowManager::Instance().SetParent(pWin, pParentWin);
	return Script_BuildNone();
}

ScriptObject* wndMgrSetPickAlways(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	UI::CWindowManager::Instance().SetPickAlways(pWin);
	return Script_BuildNone();
}

ScriptObject* wndMgrSetWndSize(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();
	int width;
	if (!ScriptTuple_GetInteger(poArgs, 1, &width))
		return Script_BuildException();
	int height;
	if (!ScriptTuple_GetInteger(poArgs, 2, &height))
		return Script_BuildException();

	pWin->SetSize(width, height);
	return Script_BuildNone();
}

ScriptObject* wndMgrSetWndPosition(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();
	int x;
	if (!ScriptTuple_GetInteger(poArgs, 1, &x))
		return Script_BuildException();
	int y;
	if (!ScriptTuple_GetInteger(poArgs, 2, &y))
		return Script_BuildException();

	pWin->SetPosition(x, y);
	return Script_BuildNone();
}

ScriptObject* wndMgrGetName(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	return Script_BuildValue("s", pWin->GetName());
}

ScriptObject* wndMgrGetWndWidth(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	return Script_BuildValue("i", pWin->GetWidth());
}

ScriptObject* wndMgrGetWndHeight(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	return Script_BuildValue("i", pWin->GetHeight());
}

ScriptObject* wndMgrGetWndLocalPosition(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	long lx, ly;
	pWin->GetPosition(&lx, &ly);

	return Script_BuildValue("ii", lx, ly);
}

ScriptObject* wndMgrGetWndGlobalPosition(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	RECT& rRect = pWindow->GetRect();
	return Script_BuildValue("ii", rRect.left, rRect.top);
}

ScriptObject* wndMgrGetWindowRect(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	RECT& rRect = pWin->GetRect();
	return Script_BuildValue("iiii", rRect.left, rRect.top, rRect.right - rRect.left, rRect.bottom - rRect.top);
}

ScriptObject* wndMgrSetWindowHorizontalAlign(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();
	int iAlign;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iAlign))
		return Script_BuildException();

	pWin->SetHorizontalAlign(iAlign);

	return Script_BuildNone();
}

ScriptObject* wndMgrSetWindowVerticalAlign(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();
	int iAlign;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iAlign))
		return Script_BuildException();

	pWin->SetVerticalAlign(iAlign);

	return Script_BuildNone();
}

ScriptObject* wndMgrIsIn(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	return Script_BuildValue("i", pWin == UI::CWindowManager::Instance().GetPointWindow());
}

ScriptObject* wndMgrGetMouseLocalPosition(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	long lx, ly;
	pWin->GetMouseLocalPosition(lx, ly);
	return Script_BuildValue("ii", lx, ly);
}

ScriptObject* wndMgrGetMousePosition(ScriptObject* poSelf, ScriptObject* poArgs)
{
	long lx, ly;
	UI::CWindowManager::Instance().GetMousePosition(lx, ly);
	return Script_BuildValue("ii", lx, ly);
}

ScriptObject* wndMgrIsDragging(ScriptObject* poSelf, ScriptObject* poArgs)
{
	return Script_BuildValue("i", UI::CWindowManager::Instance().IsDragging());
}

ScriptObject* wndMgrIsPickedWindow(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	UI::CWindow* pPickedWin = UI::CWindowManager::Instance().GetPointWindow();
	return Script_BuildValue("i", pWin == pPickedWin ? 1 : 0);
}

ScriptObject* wndMgrGetChildCount(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	return Script_BuildValue("i", pWin->GetChildCount());
}

ScriptObject* wndMgrAddFlag(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	char* pszFlag;
	if (!ScriptTuple_GetString(poArgs, 1, &pszFlag))
		return Script_BuildException();

	if (pszFlag && *pszFlag)
	{
		if (!stricmp(pszFlag, "movable"))
			pWin->AddFlag(UI::CWindow::FLAG_MOVABLE);
		else if (!stricmp(pszFlag, "limit"))
			pWin->AddFlag(UI::CWindow::FLAG_LIMIT);
		else if (!stricmp(pszFlag, "dragable"))
			pWin->AddFlag(UI::CWindow::FLAG_DRAGABLE);
		else if (!stricmp(pszFlag, "attach"))
			pWin->AddFlag(UI::CWindow::FLAG_ATTACH);
		else if (!stricmp(pszFlag, "restrict_x"))
			pWin->AddFlag(UI::CWindow::FLAG_RESTRICT_X);
		else if (!stricmp(pszFlag, "restrict_y"))
			pWin->AddFlag(UI::CWindow::FLAG_RESTRICT_Y);
		else if (!stricmp(pszFlag, "float"))
			pWin->AddFlag(UI::CWindow::FLAG_FLOAT);
		else if (!stricmp(pszFlag, "not_pick"))
			pWin->AddFlag(UI::CWindow::FLAG_NOT_PICK);
		else if (!stricmp(pszFlag, "ignore_size"))
			pWin->AddFlag(UI::CWindow::FLAG_IGNORE_SIZE);
		else if (!stricmp(pszFlag, "rtl"))
			pWin->AddFlag(UI::CWindow::FLAG_RTL);
		else if (!stricmp(pszFlag, "ltr"))
			pWin->RemoveFlag(UI::CWindow::FLAG_RTL);
		else
			TraceError("Unknown window flag %s", pszFlag);
	}

	return Script_BuildNone();
}

ScriptObject* wndMgrSetLimitBias(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int l;
	if (!ScriptTuple_GetInteger(poArgs, 1, &l))
		return Script_BuildException();
	int r;
	if (!ScriptTuple_GetInteger(poArgs, 2, &r))
		return Script_BuildException();
	int t;
	if (!ScriptTuple_GetInteger(poArgs, 3, &t))
		return Script_BuildException();
	int b;
	if (!ScriptTuple_GetInteger(poArgs, 4, &b))
		return Script_BuildException();

	pWin->SetLimitBias(l, r, t, b);
	return Script_BuildNone();
}

ScriptObject* wndMgrUpdateRect(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	pWin->UpdateRect();
	return Script_BuildNone();
}

ScriptObject* wndBarSetColor(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();
	int iColor;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iColor))
		return Script_BuildException();

	if (pWindow->IsType(UI::CBar3D::Type()))
	{
		int iLeftColor = iColor;

		int iRightColor;
		if (!ScriptTuple_GetInteger(poArgs, 2, &iRightColor))
			return Script_BuildException();
		int iCenterColor;
		if (!ScriptTuple_GetInteger(poArgs, 3, &iCenterColor))
			return Script_BuildException();

		((UI::CBar3D*)pWindow)->SetColor(iLeftColor, iRightColor, iCenterColor);
	}
	else
	{
		((UI::CWindow*)pWindow)->SetColor(iColor);
	}
	return Script_BuildNone();
}

static ScriptMethodDef s_methods[] =
	{
		// Window
		{"Register", wndMgrRegister, SCRIPT_VARARGS, NULL},
		{"RegisterSlotWindow", wndMgrRegisterSlotWindow, SCRIPT_VARARGS, NULL},
		{"RegisterGridSlotWindow", wndMgrRegisterGridSlotWindow, SCRIPT_VARARGS, NULL},
		{"RegisterTextLine", wndMgrRegisterTextLine, SCRIPT_VARARGS, NULL},
		{"RegisterMarkBox", wndMgrRegisterMarkBox, SCRIPT_VARARGS, NULL},
		{"RegisterImageBox", wndMgrRegisterImageBox, SCRIPT_VARARGS, NULL},
		{"RegisterExpandedImageBox", wndMgrRegisterExpandedImageBox, SCRIPT_VARARGS, NULL},
		{"RegisterAniImageBox", wndMgrRegisterAniImageBox, SCRIPT_VARARGS, NULL},
		{"RegisterButton", wndMgrRegisterButton, SCRIPT_VARARGS, NULL},
		{"RegisterRadioButton", wndMgrRegisterRadioButton, SCRIPT_VARARGS, NULL},
		{"RegisterToggleButton", wndMgrRegisterToggleButton, SCRIPT_VARARGS, NULL},
		{"RegisterDragButton", wndMgrRegisterDragButton, SCRIPT_VARARGS, NULL},
		{"RegisterBox", wndMgrRegisterBox, SCRIPT_VARARGS, NULL},
		{"RegisterBar", wndMgrRegisterBar, SCRIPT_VARARGS, NULL},
		{"RegisterLine", wndMgrRegisterLine, SCRIPT_VARARGS, NULL},
		{"RegisterBar3D", wndMgrRegisterBar3D, SCRIPT_VARARGS, NULL},
		{"RegisterNumberLine", wndMgrRegisterNumberLine, SCRIPT_VARARGS, NULL},
		{"Destroy", wndMgrDestroy, SCRIPT_VARARGS, NULL},
		{"AddFlag", wndMgrAddFlag, SCRIPT_VARARGS, NULL},
		{"IsRTL", wndMgrIsRTL, SCRIPT_VARARGS, NULL},
		// Base Window
		{"SetName", wndMgrSetName, SCRIPT_VARARGS, NULL},
		{"GetName", wndMgrGetName, SCRIPT_VARARGS, NULL},
		{"SetTop", wndMgrSetTop, SCRIPT_VARARGS, NULL},
		{"Show", wndMgrShow, SCRIPT_VARARGS, NULL},
		{"Hide", wndMgrHide, SCRIPT_VARARGS, NULL},
		{"IsShow", wndMgrIsShow, SCRIPT_VARARGS, NULL},
		{"SetParent", wndMgrSetParent, SCRIPT_VARARGS, NULL},
		{"SetPickAlways", wndMgrSetPickAlways, SCRIPT_VARARGS, NULL},
		{"IsFocus", wndMgrIsFocus, SCRIPT_VARARGS, NULL},
		{"SetFocus", wndMgrSetFocus, SCRIPT_VARARGS, NULL},
		{"KillFocus", wndMgrKillFocus, SCRIPT_VARARGS, NULL},
		{"Lock", wndMgrLock, SCRIPT_VARARGS, NULL},
		{"Unlock", wndMgrUnlock, SCRIPT_VARARGS, NULL},
		{"SetWindowSize", wndMgrSetWndSize, SCRIPT_VARARGS, NULL},
		{"SetWindowPosition", wndMgrSetWndPosition, SCRIPT_VARARGS, NULL},
		{"GetWindowWidth", wndMgrGetWndWidth, SCRIPT_VARARGS, NULL},
		{"GetWindowHeight", wndMgrGetWndHeight, SCRIPT_VARARGS, NULL},
		{"GetWindowLocalPosition", wndMgrGetWndLocalPosition, SCRIPT_VARARGS, NULL},
		{"GetWindowGlobalPosition", wndMgrGetWndGlobalPosition, SCRIPT_VARARGS, NULL},
		{"GetWindowRect", wndMgrGetWindowRect, SCRIPT_VARARGS, NULL},
		{"SetWindowHorizontalAlign", wndMgrSetWindowHorizontalAlign, SCRIPT_VARARGS, NULL},
		{"SetWindowVerticalAlign", wndMgrSetWindowVerticalAlign, SCRIPT_VARARGS, NULL},
		{"GetChildCount", wndMgrGetChildCount, SCRIPT_VARARGS, NULL},
		{"IsPickedWindow", wndMgrIsPickedWindow, SCRIPT_VARARGS, NULL},
		{"IsIn", wndMgrIsIn, SCRIPT_VARARGS, NULL},
		{"GetMouseLocalPosition", wndMgrGetMouseLocalPosition, SCRIPT_VARARGS, NULL},
		{"GetMousePosition", wndMgrGetMousePosition, SCRIPT_VARARGS, NULL},
		{"IsDragging", wndMgrIsDragging, SCRIPT_VARARGS, NULL},
		{"SetLimitBias", wndMgrSetLimitBias, SCRIPT_VARARGS, NULL},
		{"UpdateRect", wndMgrUpdateRect, SCRIPT_VARARGS, NULL},
		// Bar
		{"SetColor", wndBarSetColor, SCRIPT_VARARGS, NULL},

		{NULL, NULL, 0, NULL},
};

const ScriptMethodDef* WindowModuleMethods(uint32_t* puCount)
{
	*puCount = sizeof(s_methods) / sizeof(s_methods[0]) - 1;
	return s_methods;
}
