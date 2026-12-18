/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int DsrPhase_2639(int a0, int a1, int a2) __asm__("FUN_08111978");

int DsrPhase_2639(int a0, int a1, int a2)
{
    int t2;
    if (((unsigned)a0 > (unsigned)183))
        goto L2;
    F(a1, 0, int) = ((unsigned)a0 >> 1);
    F(a2, 0, int) = (a0 & 1);
    F(a1, 0, int) = (F(a1, 0, int) + 30);
    t2 = (a0 & 1);
    goto L3;
L2:
    F(a1, 0, int) = (a0 - 62);
    F(a2, 0, int) = 0;
    t2 = (a0 - 62);
L3:
    return t2;
}
