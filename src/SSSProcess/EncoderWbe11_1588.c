/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

void EncoderWbe11_1588(int a0, int a1, int a2, int a3) __asm__("FUN_080b265c");

void EncoderWbe11_1588(int a0, int a1, int a2, int a3)
{
    F(a0, 24, int) = a3;
}

void EncoderWbe11_1589(int a0, int a1, int a2, int a3) __asm__("FUN_080b266c");

void EncoderWbe11_1589(int a0, int a1, int a2, int a3)
{
    F(a1, 0, int) = 0;
    F(a2, 0, int) = 0;
    F(a3, 0, int) = F(a0, 24, int);
}
