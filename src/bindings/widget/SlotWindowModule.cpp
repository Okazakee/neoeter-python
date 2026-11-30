#include <Neoeter/Python/Bindings/StdAfx.h>
#include <Neoeter/Python/Bindings/PythonWindow.h>
#include <Neoeter/Python/Bindings/PythonSlotWindow.h>
#include <Neoeter/Python/Bindings/PythonGridSlotWindow.h>

#include "WidgetModule.h"

ScriptObject* wndMgrAppendSlot(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int iIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iIndex))
		return Script_BuildException();

	int ixPosition;
	if (!ScriptTuple_GetInteger(poArgs, 2, &ixPosition))
		return Script_BuildException();

	int iyPosition;
	if (!ScriptTuple_GetInteger(poArgs, 3, &iyPosition))
		return Script_BuildException();

	int ixCellSize;
	if (!ScriptTuple_GetInteger(poArgs, 4, &ixCellSize))
		return Script_BuildException();

	int iyCellSize;
	if (!ScriptTuple_GetInteger(poArgs, 5, &iyCellSize))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->AppendSlot(iIndex, ixPosition, iyPosition, ixCellSize, iyCellSize);

	return Script_BuildNone();
}

ScriptObject* wndMgrArrangeSlot(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int iStartIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iStartIndex))
		return Script_BuildException();

	int ixCellCount;
	if (!ScriptTuple_GetInteger(poArgs, 2, &ixCellCount))
		return Script_BuildException();

	int iyCellCount;
	if (!ScriptTuple_GetInteger(poArgs, 3, &iyCellCount))
		return Script_BuildException();

	int ixCellSize;
	if (!ScriptTuple_GetInteger(poArgs, 4, &ixCellSize))
		return Script_BuildException();

	int iyCellSize;
	if (!ScriptTuple_GetInteger(poArgs, 5, &iyCellSize))
		return Script_BuildException();

	int ixBlank;
	if (!ScriptTuple_GetInteger(poArgs, 6, &ixBlank))
		return Script_BuildException();

	int iyBlank;
	if (!ScriptTuple_GetInteger(poArgs, 7, &iyBlank))
		return Script_BuildException();

	if (!pWin->IsType(UI::CGridSlotWindow::Type()))
	{
		TraceError("wndMgr.ArrangeSlot : not a grid window");
		return Script_BuildException();
	}

	UI::CGridSlotWindow* pGridSlotWin = (UI::CGridSlotWindow*)pWin;
	pGridSlotWin->ArrangeGridSlot(iStartIndex, ixCellCount, iyCellCount, ixCellSize, iyCellSize, ixBlank, iyBlank);

	return Script_BuildNone();
}

ScriptObject* wndMgrSetSlotBaseImage(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	char* szFileName;
	if (!ScriptTuple_GetString(poArgs, 1, &szFileName))
		return Script_BuildException();

	float fr;
	if (!ScriptTuple_GetFloat(poArgs, 2, &fr))
		return Script_BuildException();
	float fg;
	if (!ScriptTuple_GetFloat(poArgs, 3, &fg))
		return Script_BuildException();
	float fb;
	if (!ScriptTuple_GetFloat(poArgs, 4, &fb))
		return Script_BuildException();
	float fa;
	if (!ScriptTuple_GetFloat(poArgs, 5, &fa))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
	{
		TraceError("wndMgr.ArrangeSlot : not a slot window");
		return Script_BuildException();
	}

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->SetSlotBaseImage(szFileName, fr, fg, fb, fa);

	return Script_BuildNone();
}

ScriptObject* wndMgrSetCoverButton(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	char* szUpImageName;
	if (!ScriptTuple_GetString(poArgs, 2, &szUpImageName))
		return Script_BuildException();
	char* szOverImageName;
	if (!ScriptTuple_GetString(poArgs, 3, &szOverImageName))
		return Script_BuildException();
	char* szDownImageName;
	if (!ScriptTuple_GetString(poArgs, 4, &szDownImageName))
		return Script_BuildException();
	char* szDisableImageName;
	if (!ScriptTuple_GetString(poArgs, 5, &szDisableImageName))
		return Script_BuildException();

	int iLeftButtonEnable;
	if (!ScriptTuple_GetInteger(poArgs, 6, &iLeftButtonEnable))
		return Script_BuildException();
	int iRightButtonEnable;
	if (!ScriptTuple_GetInteger(poArgs, 7, &iRightButtonEnable))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWindow;
	pSlotWin->SetCoverButton(iSlotIndex, szUpImageName, szOverImageName, szDownImageName, szDisableImageName, iLeftButtonEnable, iRightButtonEnable);

	return Script_BuildNone();
}

ScriptObject* wndMgrEnableCoverButton(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWindow;
	pSlotWin->EnableCoverButton(iSlotIndex);

	return Script_BuildNone();
}

ScriptObject* wndMgrDisableCoverButton(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWindow;
	pSlotWin->DisableCoverButton(iSlotIndex);

	return Script_BuildNone();
}

ScriptObject* wndMgrIsDisableCoverButton(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWindow;
	return Script_BuildValue("i", pSlotWin->IsDisableCoverButton(iSlotIndex));
}

ScriptObject* wndMgrSetAlwaysRenderCoverButton(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	int iSlotIndex;
	bool bAlwaysRender = false;

	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	if (!ScriptTuple_GetBoolean(poArgs, 2, &bAlwaysRender))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWindow;
	pSlotWin->SetAlwaysRenderCoverButton(iSlotIndex, bAlwaysRender);

	return Script_BuildNone();
}

ScriptObject* wndMgrAppendSlotButton(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	char* szUpImageName;
	if (!ScriptTuple_GetString(poArgs, 1, &szUpImageName))
		return Script_BuildException();
	char* szOverImageName;
	if (!ScriptTuple_GetString(poArgs, 2, &szOverImageName))
		return Script_BuildException();
	char* szDownImageName;
	if (!ScriptTuple_GetString(poArgs, 3, &szDownImageName))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWindow;
	pSlotWin->AppendSlotButton(szUpImageName, szOverImageName, szDownImageName);

	return Script_BuildNone();
}

ScriptObject* wndMgrAppendRequirementSignImage(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	char* szImageName;
	if (!ScriptTuple_GetString(poArgs, 1, &szImageName))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWindow;
	pSlotWin->AppendRequirementSignImage(szImageName);

	return Script_BuildNone();
}

ScriptObject* wndMgrShowSlotButton(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	int iSlotNumber;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotNumber))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWindow;
	pSlotWin->ShowSlotButton(iSlotNumber);

	return Script_BuildNone();
}

ScriptObject* wndMgrHideAllSlotButton(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWindow;
	pSlotWin->HideAllSlotButton();

	return Script_BuildNone();
}

ScriptObject* wndMgrShowRequirementSign(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	int iSlotNumber;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotNumber))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWindow;
	pSlotWin->ShowRequirementSign(iSlotNumber);

	return Script_BuildNone();
}

ScriptObject* wndMgrHideRequirementSign(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWindow;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWindow))
		return Script_BuildException();

	int iSlotNumber;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotNumber))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWindow;
	pSlotWin->HideRequirementSign(iSlotNumber);

	return Script_BuildNone();
}

ScriptObject* wndMgrRefreshSlot(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->RefreshSlot();

	return Script_BuildNone();
}

ScriptObject* wndMgrSetUseMode(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();
	int iFlag;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iFlag))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->SetUseMode(iFlag);

	return Script_BuildNone();
}

ScriptObject* wndMgrSetUsableItem(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();
	int iFlag;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iFlag))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->SetUsableItem(iFlag);

	return Script_BuildNone();
}

ScriptObject* wndMgrClearSlot(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->ClearSlot(iSlotIndex);

	return Script_BuildNone();
}

ScriptObject* wndMgrClearAllSlot(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->ClearAllSlot();

	return Script_BuildNone();
}

ScriptObject* wndMgrHasSlot(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;

	return Script_BuildValue("i", pSlotWin->HasSlot(iSlotIndex));
}

ScriptObject* wndMgrSetSlot(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	int iItemIndex;
	if (!ScriptTuple_GetInteger(poArgs, 2, &iItemIndex))
		return Script_BuildException();

	int iWidth;
	if (!ScriptTuple_GetInteger(poArgs, 3, &iWidth))
		return Script_BuildException();

	int iHeight;
	if (!ScriptTuple_GetInteger(poArgs, 4, &iHeight))
		return Script_BuildException();

	CGraphicImage* pImage;
	if (!ScriptTuple_GetHandle(poArgs, 5, &pImage))
		return Script_BuildException();

	D3DXCOLOR diffuseColor;
	ScriptObject* pTuple;
	if (!ScriptTuple_GetObject(poArgs, 6, &pTuple))
	{
		diffuseColor = D3DXCOLOR(1.0, 1.0, 1.0, 1.0);
		// return Script_BuildException();
	}
	else
	// get diffuse color from pTuple
	{
		if (ScriptTuple_Size(pTuple) != 4)
			return Script_BuildException();
		if (!ScriptTuple_GetFloat(pTuple, 0, &diffuseColor.r))
			return Script_BuildException();
		if (!ScriptTuple_GetFloat(pTuple, 1, &diffuseColor.g))
			return Script_BuildException();
		if (!ScriptTuple_GetFloat(pTuple, 2, &diffuseColor.b))
			return Script_BuildException();
		if (!ScriptTuple_GetFloat(pTuple, 3, &diffuseColor.a))
			return Script_BuildException();
	}

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->SetSlot(iSlotIndex, iItemIndex, iWidth, iHeight, pImage, diffuseColor);

	return Script_BuildNone();
}

ScriptObject* wndMgrSetSlotCount(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	int iCount;
	if (!ScriptTuple_GetInteger(poArgs, 2, &iCount))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->SetSlotCount(iSlotIndex, iCount);

	return Script_BuildNone();
}

ScriptObject* wndMgrSetSlotCountNew(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	int iGrade;
	if (!ScriptTuple_GetInteger(poArgs, 2, &iGrade))
		return Script_BuildException();

	int iCount;
	if (!ScriptTuple_GetInteger(poArgs, 3, &iCount))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->SetSlotCountNew(iSlotIndex, iGrade, iCount);

	return Script_BuildNone();
}

ScriptObject* wndMgrSetSlotCoolTime(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	float fCoolTime;
	if (!ScriptTuple_GetFloat(poArgs, 2, &fCoolTime))
		return Script_BuildException();

	float fElapsedTime = 0.0f;
	ScriptTuple_GetFloat(poArgs, 3, &fElapsedTime);

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->SetSlotCoolTime(iSlotIndex, fCoolTime, fElapsedTime);

	return Script_BuildNone();
}

ScriptObject* wndMgrSetToggleSlot(ScriptObject* poSelf, ScriptObject* poArgs)
{
	assert(!"wndMgrSetToggleSlot - \xBB\xE7\xBF\xEB\xC7\xCF\xC1\xF6 \xBE\xCA\xB4\xC2 \xC7\xD4\xBC\xF6");
	return Script_BuildNone();
}

ScriptObject* wndMgrActivateSlot(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->ActivateSlot(iSlotIndex);
	return Script_BuildNone();
}

ScriptObject* wndMgrDeactivateSlot(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->DeactivateSlot(iSlotIndex);
	return Script_BuildNone();
}

ScriptObject* wndMgrEnableSlot(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->EnableSlot(iSlotIndex);
	return Script_BuildNone();
}

ScriptObject* wndMgrDisableSlot(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->DisableSlot(iSlotIndex);
	return Script_BuildNone();
}

ScriptObject* wndMgrShowSlotBaseImage(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->ShowSlotBaseImage(iSlotIndex);
	return Script_BuildNone();
}

ScriptObject* wndMgrHideSlotBaseImage(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->HideSlotBaseImage(iSlotIndex);
	return Script_BuildNone();
}

ScriptObject* wndMgrSetSlotType(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int iType;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iType))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->SetSlotType(iType);

	return Script_BuildNone();
}

ScriptObject* wndMgrSetSlotStyle(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int iStyle;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iStyle))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->SetSlotStyle(iStyle);

	return Script_BuildNone();
}

ScriptObject* wndMgrSelectSlot(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	int iIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iIndex))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->SelectSlot(iIndex);

	return Script_BuildNone();
}

ScriptObject* wndMgrClearSelected(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->ClearSelected();

	return Script_BuildNone();
}

ScriptObject* wndMgrGetSelectedSlotCount(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	return Script_BuildValue("i", pSlotWin->GetSelectedSlotCount());
}

ScriptObject* wndMgrGetSelectedSlotNumber(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();
	int iSlotNumber;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotNumber))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	return Script_BuildValue("i", pSlotWin->GetSelectedSlotNumber(iSlotNumber));
}

ScriptObject* wndMgrIsSelectedSlot(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();
	int iSlotNumber;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotNumber))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	return Script_BuildValue("i", pSlotWin->isSelectedSlot(iSlotNumber));
}

ScriptObject* wndMgrGetSlotCount(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	return Script_BuildValue("i", pSlotWin->GetSlotCount());
}

ScriptObject* wndMgrLockSlot(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();
	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->LockSlot(iSlotIndex);
	return Script_BuildNone();
}

ScriptObject* wndMgrUnlockSlot(ScriptObject* poSelf, ScriptObject* poArgs)
{
	UI::CWindow* pWin;
	if (!ScriptTuple_GetWindow(poArgs, 0, &pWin))
		return Script_BuildException();
	int iSlotIndex;
	if (!ScriptTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Script_BuildException();

	if (!pWin->IsType(UI::CSlotWindow::Type()))
		return Script_BuildException();

	UI::CSlotWindow* pSlotWin = (UI::CSlotWindow*)pWin;
	pSlotWin->UnlockSlot(iSlotIndex);
	return Script_BuildNone();
}

static ScriptMethodDef s_methods[] =
	{
		// Slot Window
		{"AppendSlot", wndMgrAppendSlot, SCRIPT_VARARGS, NULL},
		{"ArrangeSlot", wndMgrArrangeSlot, SCRIPT_VARARGS, NULL},
		{"ClearSlot", wndMgrClearSlot, SCRIPT_VARARGS, NULL},
		{"ClearAllSlot", wndMgrClearAllSlot, SCRIPT_VARARGS, NULL},
		{"HasSlot", wndMgrHasSlot, SCRIPT_VARARGS, NULL},
		{"SetSlot", wndMgrSetSlot, SCRIPT_VARARGS, NULL},
		{"SetSlotCount", wndMgrSetSlotCount, SCRIPT_VARARGS, NULL},
		{"SetSlotCountNew", wndMgrSetSlotCountNew, SCRIPT_VARARGS, NULL},
		{"SetSlotCoolTime", wndMgrSetSlotCoolTime, SCRIPT_VARARGS, NULL},
		{"SetToggleSlot", wndMgrSetToggleSlot, SCRIPT_VARARGS, NULL},
		{"ActivateSlot", wndMgrActivateSlot, SCRIPT_VARARGS, NULL},
		{"DeactivateSlot", wndMgrDeactivateSlot, SCRIPT_VARARGS, NULL},
		{"EnableSlot", wndMgrEnableSlot, SCRIPT_VARARGS, NULL},
		{"DisableSlot", wndMgrDisableSlot, SCRIPT_VARARGS, NULL},
		{"ShowSlotBaseImage", wndMgrShowSlotBaseImage, SCRIPT_VARARGS, NULL},
		{"HideSlotBaseImage", wndMgrHideSlotBaseImage, SCRIPT_VARARGS, NULL},
		{"SetSlotType", wndMgrSetSlotType, SCRIPT_VARARGS, NULL},
		{"SetSlotStyle", wndMgrSetSlotStyle, SCRIPT_VARARGS, NULL},
		{"SetSlotBaseImage", wndMgrSetSlotBaseImage, SCRIPT_VARARGS, NULL},
		{"SetCoverButton", wndMgrSetCoverButton, SCRIPT_VARARGS, NULL},
		{"EnableCoverButton", wndMgrEnableCoverButton, SCRIPT_VARARGS, NULL},
		{"DisableCoverButton", wndMgrDisableCoverButton, SCRIPT_VARARGS, NULL},
		{"IsDisableCoverButton", wndMgrIsDisableCoverButton, SCRIPT_VARARGS, NULL},
		{"SetAlwaysRenderCoverButton", wndMgrSetAlwaysRenderCoverButton, SCRIPT_VARARGS, NULL},
		{"AppendSlotButton", wndMgrAppendSlotButton, SCRIPT_VARARGS, NULL},
		{"AppendRequirementSignImage", wndMgrAppendRequirementSignImage, SCRIPT_VARARGS, NULL},
		{"ShowSlotButton", wndMgrShowSlotButton, SCRIPT_VARARGS, NULL},
		{"HideAllSlotButton", wndMgrHideAllSlotButton, SCRIPT_VARARGS, NULL},
		{"ShowRequirementSign", wndMgrShowRequirementSign, SCRIPT_VARARGS, NULL},
		{"HideRequirementSign", wndMgrHideRequirementSign, SCRIPT_VARARGS, NULL},
		{"RefreshSlot", wndMgrRefreshSlot, SCRIPT_VARARGS, NULL},
		{"SetUseMode", wndMgrSetUseMode, SCRIPT_VARARGS, NULL},
		{"SetUsableItem", wndMgrSetUsableItem, SCRIPT_VARARGS, NULL},
		{"SelectSlot", wndMgrSelectSlot, SCRIPT_VARARGS, NULL},
		{"ClearSelected", wndMgrClearSelected, SCRIPT_VARARGS, NULL},
		{"GetSelectedSlotCount", wndMgrGetSelectedSlotCount, SCRIPT_VARARGS, NULL},
		{"GetSelectedSlotNumber", wndMgrGetSelectedSlotNumber, SCRIPT_VARARGS, NULL},
		{"IsSelectedSlot", wndMgrIsSelectedSlot, SCRIPT_VARARGS, NULL},
		{"GetSlotCount", wndMgrGetSlotCount, SCRIPT_VARARGS, NULL},
		{"LockSlot", wndMgrLockSlot, SCRIPT_VARARGS, NULL},
		{"UnlockSlot", wndMgrUnlockSlot, SCRIPT_VARARGS, NULL},

		{NULL, NULL, 0, NULL},
};

const ScriptMethodDef* SlotWindowModuleMethods(uint32_t* puCount)
{
	*puCount = sizeof(s_methods) / sizeof(s_methods[0]) - 1;
	return s_methods;
}
