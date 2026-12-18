/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080a7b6c();
void FUN_080a7b6c_v() __asm__("FUN_080a7b6c");

int EncoderWbe11_1479(int a0, int a1) __asm__("FUN_080a7c74");

int EncoderWbe11_1479(int a0, int a1)
{
    int t3, t5;
    FUN_080a7b6c_v(a0, -a1);
    if (!(F(a0, 72, int) == 0)) {
        t5 = 0;
        goto L2;
    }
    t3 = (F(a0, 76, int) + (F(a0, 80, int) << 2));
    t5 = t3;
L2:
    return t5;
}
