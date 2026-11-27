/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int bt_evToState(unsigned char ev) __asm__("FUN_08201044");

int bt_evToState(unsigned char ev)
{
    switch (ev) {
    case 5:
        return 1;
    case 8:
    case 34:
        return 2;
    default:
        return 0;
    }
}
