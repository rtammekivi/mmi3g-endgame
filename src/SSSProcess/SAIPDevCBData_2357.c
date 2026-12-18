/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int SAIPDevCBData_2357(int a0, int a1) __asm__("FUN_080ffd68");

int SAIPDevCBData_2357(int a0, int a1)
{
    int t3;
    if (!(a0 >= 0)) {
        t3 = 5;
        goto L5;
    }
    if ((a0 > 63)) {
        t3 = 5;
        goto L5;
    }
    if ((a1 == 0))
        goto L4;
    if ((F((135793096 + (a0 << 2)), 0, int) == 0)) {
        t3 = 5;
        goto L5;
    }
L4:
    t3 = 0;
L5:
    return t3;
}
