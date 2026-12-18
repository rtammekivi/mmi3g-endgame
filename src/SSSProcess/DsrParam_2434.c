/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_081043d8();

int DsrParam_2434(int a0, int a1) __asm__("FUN_08105208");

int DsrParam_2434(int a0, int a1)
{
    int t1, t2, t3;
    t1 = FUN_081043d8(a0, 0, a1);
    if ((t1 == 0)) {
        t3 = -2147483648;
        goto L2;
    }
    t2 = F(t1, 8, int);
    t3 = t2;
L2:
    return t3;
}
