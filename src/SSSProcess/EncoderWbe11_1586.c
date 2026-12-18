/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_08049454();

int EncoderWbe11_1586(int a0) __asm__("FUN_080b24dc");

int EncoderWbe11_1586(int a0)
{
    int t1, t5, t7;
    if ((a0 == 0))
        goto L3;
    t1 = F(a0, 0, int);
    if ((F(a0, 0, int) == 0))
        goto L3;
    FUN_08049454(F(t1, 8, int));
    t5 = F(F(a0, 0, int), 12, int);
    F(F(a0, 0, int), 8, int) = 0;
    FUN_08049454(t5);
    t7 = F(a0, 0, int);
    F(F(a0, 0, int), 12, int) = 0;
    FUN_08049454(t7);
    F(a0, 0, int) = 0;
L3:
    return 0;
}
