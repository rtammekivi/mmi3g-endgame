/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08048440();
void FUN_08048440_v() __asm__("FUN_08048440");

int DsrPhase_2625(int a0, int a1) __asm__("FUN_08110848");

int DsrPhase_2625(int a0, int a1)
{
    int t1, t6, t7, t10;
    t1 = F(a0, 0, int);
    t6 = t1;
    t7 = a1;
L1:
    if ((t6 == 0))
        goto L3;
    FUN_08048440_v(F(t6, 12, int), (t7 + 5));
    t10 = F(t6, 184, int);
    t6 = t10;
    goto L1;
L3:
    return 0;
}

int DsrPhase_2626(int a0, int a1) __asm__("FUN_08110880");

int DsrPhase_2626(int a0, int a1)
{
    int t1, t2, t8;
    t1 = a0;
    t2 = (-15728641 & a1);
    goto L3;
L1:
    if ((F(t1, 4, int) == t2))
        goto L4;
    t8 = F(t1, 0, int);
    t1 = t8;
L3:
    if (!(t1 == 0))
        goto L1;
L4:
    return t1;
}
