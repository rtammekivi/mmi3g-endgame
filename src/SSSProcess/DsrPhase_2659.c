/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int DsrPhase_2659(int a0) __asm__("FUN_08112aae");

int DsrPhase_2659(int a0)
{
    int t1, t2, t4;
    if ((a0 == 0)) {
        t4 = -2;
        goto L3;
    }
    t1 = F(a0, 8, int);
    if ((F(a0, 8, int) == 0)) {
        t4 = -2;
        goto L3;
    }
    t2 = F(t1, 0, short);
    t4 = t2;
L3:
    return t4;
}
