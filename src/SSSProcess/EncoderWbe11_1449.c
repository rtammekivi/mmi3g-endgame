/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080a7a14();

int EncoderWbe11_1449(int a0) __asm__("FUN_080a6f78");

int EncoderWbe11_1449(int a0)
{
    int t2;
    t2 = FUN_080a7a14(a0, F(a0, 164, int));
    if (!(t2 == 0))
        goto L2;
    F(a0, 72, int) = 1;
    goto L3;
L2:
    F(t2, 12, int) = 1;
L3:
    return t2;
}
