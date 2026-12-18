/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer -nopad */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))

int FUN_080d3198();

void TtsUtil_1833(int a0, int a1) __asm__("FUN_080d328c");

void TtsUtil_1833(int a0, int a1)
{
    FUN_080d3198(a0, a1, 0);
}

void TtsUtil_1834(int a0, int a1) __asm__("FUN_080d32a4");

void TtsUtil_1834(int a0, int a1)
{
    FUN_080d3198(a0, a1, 1);
}

void TtsUtil_1835(int a0, int a1) __asm__("FUN_080d32bc");

void TtsUtil_1835(int a0, int a1)
{
    FUN_080d3198(a0, a1, 2);
}

void TtsUtil_1836(int a0) __asm__("FUN_080d32d4");

void TtsUtil_1836(int a0)
{
    F(a0, 788, int) = 0;
    F(a0, 792, int) = 0;
    F(a0, 796, int) = 0;
    F(a0, 784, int) = 0;
    F(a0, 800, int) = 0;
    F(a0, 812, int) = 0;
    F(a0, 808, int) = 0;
    F(a0, 804, int) = 0;
    F(a0, 816, int) = -1;
}
