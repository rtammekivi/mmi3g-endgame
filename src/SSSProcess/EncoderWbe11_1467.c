/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080a78b0();

int EncoderWbe11_1467(int a0, int a1) __asm__("FUN_080a79d8");

int EncoderWbe11_1467(int a0, int a1)
{
    int t2, t3, t6;
    if (!(F(a1, 12, int) == 0))
        goto L3;
    t2 = FUN_080a78b0(a0, a1);
    if (!(t2 == 0))
        goto L3;
    F(a0, 72, int) = 1;
    t6 = t2;
    goto L4;
L3:
    t3 = F(a1, 12, int);
    F(a1, 12, int) = F(F(a1, 12, int), 0, int);
    t6 = t3;
L4:
    return t6;
}
