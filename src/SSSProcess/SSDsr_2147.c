/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049080();

int SSDsr_2147(int a0, int a1, int a2) __asm__("FUN_080f2750");

int SSDsr_2147(int a0, int a1, int a2)
{
    int t4, t5, t6;
    if (!(((a0 == 0) | (a2 == 0)) == 0))
        goto L2;
    if (!(a1 == 0))
        goto L3;
L2:
    t6 = 0;
    goto L5;
L3:
    if (!(F(a0, 12, int) == 1)) {
        t6 = 0;
        goto L5;
    }
    t4 = FUN_08049080(F(a0, 4, int), a2, a1);
    t5 = (t4 == 0);
    t6 = t5;
L5:
    return t6;
}
