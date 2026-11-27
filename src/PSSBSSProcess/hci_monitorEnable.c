/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern int hci_monitorOn __asm__("d_083b6eb8");

int hci_monitorEnable(void) __asm__("FUN_081e2528");

int hci_monitorEnable(void)
{
    hci_monitorOn = 1;
    return 0;
}
