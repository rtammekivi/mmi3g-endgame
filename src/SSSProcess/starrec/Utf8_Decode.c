/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int Utf8_Decode(const char **p, unsigned int *out) __asm__("FUN_081130cc");

int Utf8_Decode(const char **p, unsigned int *out)
{
    unsigned char n;
    unsigned char mask;
    unsigned int min;
    char c;

    *out = 0;
    c = **p;
    if (c >= 0) {
        mask = 0x7f;
        n = 1;
        min = 0;
    } else if ((unsigned char)c <= 0xdf) {
        mask = 0x1f;
        n = 2;
        min = 0x80;
    } else if ((unsigned char)c <= 0xef) {
        mask = 0x0f;
        n = 3;
        min = 0x800;
    } else {
        min = 0x10000;
        mask = 0x07;
        n = 4;
    }
    while (n--) {
        if (((unsigned char)**p & ~mask) != ((mask << 1) ^ 0xfe))
            return 0;
        *out <<= 6;
        *out += mask & *(*p)++;
        mask = 0x3f;
    }
    return *out >= min;
}
