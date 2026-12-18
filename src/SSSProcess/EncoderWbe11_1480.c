/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int EncoderWbe11_1480(int a0, int a1, int a2) __asm__("FUN_080a7ca4");

int EncoderWbe11_1480(int a0, int a1, int a2)
{
    return F(((a2 << 2) + F(((a1 << 2) + a0), 84, int)), 0, int);
}

int EncoderWbe11_1481(int a0, int a1, int a2, int a3) __asm__("FUN_080a7cc0");

int EncoderWbe11_1481(int a0, int a1, int a2, int a3)
{
    int t1;
    t1 = F(((a1 << 2) + a0), 84, int);
    F(((a2 << 2) + F(((a1 << 2) + a0), 84, int)), 0, int) = a3;
    return t1;
}

int EncoderWbe11_1482(int a0, int a1, int a2) __asm__("FUN_080a7cdc");

int EncoderWbe11_1482(int a0, int a1, int a2)
{
    return F(((a2 << 2) + F(((a1 << 2) + a0), 84, int)), 0, int);
}

int EncoderWbe11_1483(int a0, int a1, int a2, int a3) __asm__("FUN_080a7cf8");

int EncoderWbe11_1483(int a0, int a1, int a2, int a3)
{
    int t1;
    t1 = F(((a1 << 2) + a0), 84, int);
    F(((a2 << 2) + F(((a1 << 2) + a0), 84, int)), 0, int) = a3;
    return t1;
}
