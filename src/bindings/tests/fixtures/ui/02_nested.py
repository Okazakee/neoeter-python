# UI regression fixture: parent frame with three children (one hidden).
import wndMgr


class ParentWindow(object):
    def __init__(self):
        self.hWnd = wndMgr.Register(self, 'GAME')
        wndMgr.SetName(self.hWnd, 'Frame')
        wndMgr.SetWindowPosition(self.hWnd, 10, 20)
        wndMgr.SetWindowSize(self.hWnd, 400, 300)
        wndMgr.Show(self.hWnd)


class ChildWindow(object):
    def __init__(self, parent_hwnd, name, x, y, w, h, visible):
        self.hWnd = wndMgr.Register(self, 'GAME')
        wndMgr.SetName(self.hWnd, name)
        wndMgr.SetParent(self.hWnd, parent_hwnd)
        wndMgr.SetWindowPosition(self.hWnd, x, y)
        wndMgr.SetWindowSize(self.hWnd, w, h)
        if visible:
            wndMgr.Show(self.hWnd)
        else:
            wndMgr.Hide(self.hWnd)


frame = ParentWindow()
header = ChildWindow(frame.hWnd, 'Header', 8, 8, 384, 32, True)
body = ChildWindow(frame.hWnd, 'Body', 8, 48, 384, 200, True)
footer = ChildWindow(frame.hWnd, 'Footer', 8, 256, 384, 32, False)
