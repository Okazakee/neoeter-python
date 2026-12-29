# UI regression fixture: one window with name, geometry and visibility.
import wndMgr


class BasicWindow(object):
    def __init__(self):
        self.hWnd = wndMgr.Register(self, 'GAME')
        wndMgr.SetName(self.hWnd, 'MainPanel')
        wndMgr.SetWindowPosition(self.hWnd, 40, 30)
        wndMgr.SetWindowSize(self.hWnd, 320, 240)
        wndMgr.Show(self.hWnd)


win = BasicWindow()
