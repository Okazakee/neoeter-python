# UI regression fixture: text line, number line, button and image box.
import wndMgr


class LabelWindow(object):
    def __init__(self, parent_hwnd, name, text, x, y, w, h):
        self.hWnd = wndMgr.RegisterTextLine(self, 'GAME')
        wndMgr.SetName(self.hWnd, name)
        wndMgr.SetParent(self.hWnd, parent_hwnd)
        wndMgr.SetWindowPosition(self.hWnd, x, y)
        wndMgr.SetWindowSize(self.hWnd, w, h)
        wndMgr.SetText(self.hWnd, text)
        wndMgr.SetFontColor(self.hWnd, 0xFFFFFFFF)
        wndMgr.Show(self.hWnd)


class NumberWindow(object):
    def __init__(self, parent_hwnd, name, number, x, y, w, h):
        self.hWnd = wndMgr.RegisterNumberLine(self, 'GAME')
        wndMgr.SetName(self.hWnd, name)
        wndMgr.SetParent(self.hWnd, parent_hwnd)
        wndMgr.SetWindowPosition(self.hWnd, x, y)
        wndMgr.SetWindowSize(self.hWnd, w, h)
        wndMgr.SetNumber(self.hWnd, number)
        wndMgr.Show(self.hWnd)


class PanelWindow(object):
    def __init__(self):
        self.hWnd = wndMgr.Register(self, 'GAME')
        wndMgr.SetName(self.hWnd, 'ControlsPanel')
        wndMgr.SetWindowPosition(self.hWnd, 24, 16)
        wndMgr.SetWindowSize(self.hWnd, 360, 220)
        wndMgr.Show(self.hWnd)


panel = PanelWindow()
title = LabelWindow(panel.hWnd, 'Title', 'Controls', 12, 10, 200, 24)
value = NumberWindow(panel.hWnd, 'Gold', '1234567', 12, 40, 120, 20)
button = wndMgr.RegisterButton(panel.hWnd, 'GAME')
wndMgr.SetName(button, 'Confirm')
wndMgr.SetParent(button, panel.hWnd)
wndMgr.SetWindowPosition(button, 12, 72)
wndMgr.SetWindowSize(button, 90, 28)
wndMgr.Show(button)
imagebox = wndMgr.RegisterImageBox(panel.hWnd, 'GAME')
wndMgr.SetName(imagebox, 'Icon')
wndMgr.SetParent(imagebox, panel.hWnd)
wndMgr.SetWindowPosition(imagebox, 12, 112)
wndMgr.SetWindowSize(imagebox, 48, 48)
wndMgr.Show(imagebox)
