/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern int hci_monitorMode __asm__("d_083b6ebc");

void hci_monitorSetMode(int mode) __asm__("FUN_081e2554");

void hci_monitorSetMode(int mode)
{
    hci_monitorMode = mode;
}
