/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int DsrPhase_2524(int a0) __asm__("FUN_0810b924");

int DsrPhase_2524(int a0)
{
    int t1, t3;
    if ((a0 == 0)) {
        t3 = 0;
        goto L2;
    }
    t1 = F(F(a0, 0, int), 80, int);
    t3 = t1;
L2:
    return t3;
}
