/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int DsrPhase_2518(int a0) __asm__("FUN_0810b4ae");

int DsrPhase_2518(int a0)
{
    int t1, t2;
    t1 = F(a0, 16, int);
    t2 = F(F(a0, 16, int), 0, int);
    if (!(F(F(a0, 16, int), 0, int) > 0))
        goto L2;
    F(t1, 4, int) = t2;
L2:
    F(t1, 0, int) = 0;
    return 0;
}
