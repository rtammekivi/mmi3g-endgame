extern int tef_data(int a, int b, int c, int d, int e, int f, int g, int h) __asm__("FUN_00015afc");

int tef_byte_args(int a, int b, int c, int d, unsigned char e, unsigned char f, unsigned char g) __asm__("FUN_00016a34");

int tef_byte_args(int a, int b, int c, int d, unsigned char e, unsigned char f, unsigned char g)
{
    return tef_data(a, b, c, d, e, f, g, 4);
}
