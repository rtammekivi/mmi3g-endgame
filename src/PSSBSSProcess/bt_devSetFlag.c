/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern int bt_devFlag __asm__("d_083b6ea8");

int bt_devSetFlag(int v) __asm__("FUN_081e06f0");

int bt_devSetFlag(int v)
{
    bt_devFlag = v;
    return 1;
}
