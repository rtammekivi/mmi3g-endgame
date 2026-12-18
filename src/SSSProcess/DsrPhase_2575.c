/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int DsrPhase_2575(int a0) __asm__("FUN_0810e3cc");

int DsrPhase_2575(int a0)
{
    int t1, t3;
    if ((a0 > 1230)) {
        t3 = 0;
        goto L5;
    }
    if ((a0 > 1080)) {
        t3 = 1;
        goto L5;
    }
    if ((a0 > 1010)) {
        t3 = 2;
        goto L5;
    }
    if (!(a0 >= 0)) {
        t3 = 4096;
        goto L5;
    }
    t1 = F((135773860 + (a0 << 2)), 0, int);
    t3 = t1;
L5:
    return t3;
}
