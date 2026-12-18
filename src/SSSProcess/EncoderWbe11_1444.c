/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080a7a14();

int EncoderWbe11_1444(int a0) __asm__("FUN_080a5aa0");

int EncoderWbe11_1444(int a0)
{
    int t1, t3, t4;
    t1 = F(a0, 156, int);
    F(a0, 148, int) = (F(a0, 148, int) + 1);
    t3 = FUN_080a7a14(a0, t1);
    if (!(t3 == 0))
        goto L2;
    F(a0, 72, int) = 1;
    goto L3;
L2:
    F(t3, 0, int) = F(a0, 152, int);
    t4 = F(a0, 148, int);
    F(a0, 152, int) = t3;
    F(t3, 4, int) = t4;
    F(t3, 8, int) = F(a0, 176, int);
    F(t3, 12, int) = 0;
    F(t3, 16, int) = -1;
L3:
    return t3;
}
