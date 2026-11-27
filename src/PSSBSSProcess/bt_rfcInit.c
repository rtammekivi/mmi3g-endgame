/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int bt_rfcInitState(void) __asm__("FUN_081f8ac4");
int bt_rfcL2Register(void) __asm__("FUN_081f7ee8");

int bt_rfcInit(void) __asm__("FUN_081f7ea8");

int bt_rfcInit(void)
{
    int r;

    r = bt_rfcInitState();
    if (r == 0)
        r = bt_rfcL2Register();
    return r;
}

