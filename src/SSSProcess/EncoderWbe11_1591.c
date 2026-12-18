/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

void EncoderWbe11_1591(int a0, int a1, int a2) __asm__("FUN_080b26a0");

void EncoderWbe11_1591(int a0, int a1, int a2)
{
    F(a0, 80, int) = a1;
    F(a0, 88, int) = a2;
}

void EncoderWbe11_1592(int a0, int a1, int a2) __asm__("FUN_080b26b4");

void EncoderWbe11_1592(int a0, int a1, int a2)
{
    F(a0, 84, int) = a1;
    F(a0, 92, int) = a2;
}
