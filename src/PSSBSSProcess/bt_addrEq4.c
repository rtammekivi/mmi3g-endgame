/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

int bt_addrEq4(unsigned short *a, unsigned short *b) __asm__("FUN_081ed9e4");

int bt_addrEq4(unsigned short *a, unsigned short *b)
{
    if (a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3])
        return 1;
    return 0;
}
