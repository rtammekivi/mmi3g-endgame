/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

void FUN_08113a18_v() __asm__("FUN_08113a18");

void DsrPhase_2687(int a0, int a1) __asm__("FUN_08113a18");

void DsrPhase_2687(int a0, int a1)
{
    int t1, t3;
    if ((a1 == 0))
        goto L6;
    t1 = F(a1, 24, int);
    if ((F(a1, 24, int) == 0))
        goto L3;
    FUN_08113a18_v(a0, t1);
L3:
    t3 = F(a1, 28, int);
    if ((F(a1, 28, int) == 0))
        goto L5;
    FUN_08113a18_v(a0, t3);
L5:
    F(a1, 32, int) = -4;
L6:
    ;
}
