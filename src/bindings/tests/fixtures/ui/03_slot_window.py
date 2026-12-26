# UI regression fixture: slot window with five slots.
import wndMgr


class InventoryWindow(object):
    def __init__(self):
        self.hWnd = wndMgr.RegisterSlotWindow(self, 'GAME')
        wndMgr.SetName(self.hWnd, 'Inventory')
        wndMgr.SetWindowPosition(self.hWnd, 60, 40)
        wndMgr.SetWindowSize(self.hWnd, 176, 176)
        wndMgr.Show(self.hWnd)
        for slot in range(4):
            wndMgr.AppendSlot(self.hWnd, slot, (slot % 2) * 40, (slot // 2) * 40, 40, 40)
        wndMgr.AppendSlot(self.hWnd, 4, 0, 80, 40, 40)


inv = InventoryWindow()
