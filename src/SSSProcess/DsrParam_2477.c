/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_0804a6ec();

int DsrParam_2477(int a0, int a1, int a2) __asm__("FUN_08107a58");

int DsrParam_2477(int a0, int a1, int a2)
{
    int t2, t3, t5, t7;
    if (!(a2 > F(a1, 0, int)))
        goto L5;
    t2 = (a2 * 5);
    t3 = t2;
    if (((a2 * 5) >= 0))
        goto L3;
    t3 = (t2 + 3);
L3:
    t5 = FUN_0804a6ec(F(a0, 0, int), (((t3 >> 1) >> 1) + 20));
    t7 = 54032;
    if ((t5 == 0))
        goto L6;
    F(a0, 0, int) = t5;
    F(a1, 0, int) = (((t3 >> 1) >> 1) + 20);
L5:
    t7 = 0;
L6:
    return t7;
}
