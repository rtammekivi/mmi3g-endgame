/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080a7c20();
int FUN_080a7c74();

void EncoderWbe11_1490(int a0) __asm__("FUN_080a7e88");

void EncoderWbe11_1490(int a0)
{
    int t1;
    t1 = FUN_080a7c20(a0, 10);
    if ((t1 == 0))
        goto L2;
    F(t1, 36, int) = F(a0, 116, int);
    F(t1, 32, int) = F(a0, 112, int);
    F(t1, 16, int) = F(a0, 136, int);
    F(t1, 20, int) = F(a0, 140, int);
    F(t1, 4, int) = F(a0, 88, int);
    F(t1, 8, int) = F(a0, 100, int);
    F(t1, 12, int) = F(a0, 92, int);
    F(t1, 0, int) = F(a0, 96, int);
    F(t1, 24, int) = F(a0, 128, int);
    F(t1, 28, int) = F(a0, 132, int);
L2:
    F(a0, 220, int) = (F(a0, 220, int) + 1);
}

void EncoderWbe11_1491(int a0) __asm__("FUN_080a7ee4");

void EncoderWbe11_1491(int a0)
{
    int t1;
    t1 = FUN_080a7c74(a0, 10);
    if ((t1 == 0))
        goto L2;
    F(a0, 116, int) = F(t1, 36, int);
    F(a0, 112, int) = F(t1, 32, int);
    F(a0, 136, int) = F(t1, 16, int);
    F(a0, 140, int) = F(t1, 20, int);
    F(a0, 88, int) = F(t1, 4, int);
    F(a0, 100, int) = F(t1, 8, int);
    F(a0, 92, int) = F(t1, 12, int);
    F(a0, 96, int) = F(t1, 0, int);
    F(a0, 128, int) = F(t1, 24, int);
    F(a0, 132, int) = F(t1, 28, int);
L2:
    F(a0, 220, int) = (F(a0, 220, int) - 1);
}
