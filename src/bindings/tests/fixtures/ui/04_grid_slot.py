# UI regression fixture: grid slot window laid out as a 4x3 grid.
import wndMgr


class GridWindow(object):
    def __init__(self):
        self.hWnd = wndMgr.RegisterGridSlotWindow(self, 'GAME')
        wndMgr.SetName(self.hWnd, 'GridBag')
        wndMgr.SetWindowPosition(self.hWnd, 60, 40)
        wndMgr.SetWindowSize(self.hWnd, 200, 160)
        wndMgr.Show(self.hWnd)
        wndMgr.ArrangeSlot(self.hWnd, 0, 4, 3, 40, 40, 40, 40)


grid = GridWindow()
