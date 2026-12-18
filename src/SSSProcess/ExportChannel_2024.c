/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int ExportChannel_2024(int a0, int a1) __asm__("FUN_080e37e4");

int ExportChannel_2024(int a0, int a1)
{
    int t1, t6;
    t6 = 0;
    if ((a0 == 0))
        goto L2;
    t1 = F(a0, 16, int);
    if ((((F(a0, 16, int) == 0) | (a1 == 0)) == 0))
        goto L3;
L2:
    t6 = 2;
    goto L6;
L3:
    if ((F(t1, 16, int) == 0))
        goto L5;
    t6 = 4;
    goto L6;
L5:
    F(t1, 4, int) = a1;
    F(t1, 16, int) = 1;
L6:
    return t6;
}
