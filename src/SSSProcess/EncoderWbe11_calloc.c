/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int FUN_08048168();
int FUN_080487dc();
int FUN_08049454();
int FUN_0804b1f8();

int EncoderWbe11_calloc(int a, int b, int c, int d) __asm__("FUN_080a7d14");

int EncoderWbe11_calloc(int a, int b, int c, int d)
{
    return FUN_08048168(a, b, c, d);
}

int EncoderWbe11_free(int a, int b, int c, int d) __asm__("FUN_080a7d28");

int EncoderWbe11_free(int a, int b, int c, int d)
{
    return FUN_08049454(a, b, c, d);
}

int EncoderWbe11_memset(int a, int b, int c, int d) __asm__("FUN_080a7d3c");

int EncoderWbe11_memset(int a, int b, int c, int d)
{
    return FUN_080487dc(a, b, c, d);
}

int EncoderWbe11_memmove(int a, int b, int c, int d) __asm__("FUN_080a7d50");

int EncoderWbe11_memmove(int a, int b, int c, int d)
{
    return FUN_0804b1f8(a, b, c, d);
}
