/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

int bt_scanParValid(unsigned short ival, unsigned short win) __asm__("FUN_081edbac");

int bt_scanParValid(unsigned short ival, unsigned short win)
{
    if ((ival == 0 && win == 0) || (win >= 18 && win <= 0x1000 && ival > 17 && ival <= 0x1000))
        return 1;
    return 0;
}
