/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned char sml_UIntToStr(char *dst, unsigned int v) __asm__("FUN_080b2d94");

unsigned char sml_UIntToStr(char *dst, unsigned int v)
{
    char buf[12];
    unsigned char n = 0;
    unsigned char len;

    do {
        buf[n++] = v % 10 + '0';
        v /= 10;
    } while (v != 0);
    len = n + 1;
    while (n != 0)
        *dst++ = buf[--n];
    *dst = 0;
    return len;
}
