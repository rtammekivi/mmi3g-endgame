/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080a7278();
int FUN_080a7a14();

void EncoderWbe11_1493(int a0) __asm__("FUN_080a7f78");

void EncoderWbe11_1493(int a0)
{
    FUN_080a7a14(a0, F(a0, 168, int));
}

int EncoderWbe11_1494(int a0, int a1) __asm__("FUN_080a7f94");

int EncoderWbe11_1494(int a0, int a1)
{
    int t1, t2;
    t1 = FUN_080a7278(a0, a1);
    if ((t1 == 0)) {
        t2 = 0;
        goto L2;
    }
    t2 = t1;
L2:
    return t2;
}
