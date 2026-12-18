/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080a79d8();
int FUN_080a7d3c();
void FUN_080a7d3c_v() __asm__("FUN_080a7d3c");

int EncoderWbe11_1468(int a0, int a1) __asm__("FUN_080a7a14");

int EncoderWbe11_1468(int a0, int a1)
{
    int t1;
    t1 = FUN_080a79d8();
    if ((t1 == 0))
        goto L2;
    FUN_080a7d3c_v(t1, 0, F(a1, 4, int));
L2:
    return t1;
}
