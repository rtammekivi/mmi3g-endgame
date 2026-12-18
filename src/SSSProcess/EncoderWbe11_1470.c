/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int EncoderWbe11_1470(int a0) __asm__("FUN_080a7a66");

int EncoderWbe11_1470(int a0)
{
    int t1, t2, t3, t4;
    t1 = F(a0, 80, int);
    if (!(F(a0, 80, int) == 0))
        goto L2;
    F(a0, 72, int) = 13;
    t4 = t1;
    goto L3;
L2:
    t2 = F(a0, 76, int);
    F(a0, 80, int) = (t1 - 1);
    t3 = F((t2 + ((t1 - 1) << 2)), 0, int);
    t4 = t3;
L3:
    return t4;
}

int EncoderWbe11_1471(int a0) __asm__("FUN_080a7a8c");

int EncoderWbe11_1471(int a0)
{
    int t1, t2, t3, t4;
    t1 = F(a0, 80, int);
    if (!(F(a0, 80, int) == 0))
        goto L2;
    F(a0, 72, int) = 13;
    t4 = t1;
    goto L3;
L2:
    t2 = F(a0, 76, int);
    F(a0, 80, int) = (t1 - 1);
    t3 = F((t2 + ((t1 - 1) << 2)), 0, int);
    t4 = t3;
L3:
    return t4;
}

int EncoderWbe11_1472(int a0, int a1) __asm__("FUN_080a7ab2");

int EncoderWbe11_1472(int a0, int a1)
{
    return F((F(a0, 76, int) + (((F(a0, 80, int) - a1) - 1) << 2)), 0, int);
}

int EncoderWbe11_1473(int a0, int a1) __asm__("FUN_080a7ace");

int EncoderWbe11_1473(int a0, int a1)
{
    return F((F(a0, 76, int) + (((F(a0, 80, int) - a1) - 1) << 2)), 0, int);
}
