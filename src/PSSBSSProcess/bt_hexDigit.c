/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int bt_hexDigit(int v) __asm__("FUN_081fa9a8");

int bt_hexDigit(int v)
{
    v &= 15;
    if (v > 9)
        v += 39;
    return v + 48;
}
