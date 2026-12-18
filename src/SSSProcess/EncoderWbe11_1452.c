/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080a6f78();

int EncoderWbe11_1452(int a0, int a1) __asm__("FUN_080a70d8");

int EncoderWbe11_1452(int a0, int a1)
{
    int t1, t2;
    t1 = FUN_080a6f78(a0);
    if (!(F(a0, 72, int) == 0)) {
        t2 = 0;
        goto L2;
    }
    F(t1, 0, int) = a1;
    F(t1, 8, int) = 1;
    F(t1, 4, int) = 1;
    t2 = t1;
L2:
    return t2;
}
