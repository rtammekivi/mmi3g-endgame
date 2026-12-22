/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int Utf8_Read(const char **in, unsigned int *out)
{
    unsigned int min;
    unsigned int mask;
    int n;
    char c;

    *out = 0;
    c = **in;
    if (c >= 0) {
        mask = 0x7f;
        n = 1;
        min = 0;
    } else if ((unsigned char)c < 0xe0) {
        mask = 0x1f;
        n = 2;
        min = 0x80;
    } else if ((unsigned char)c < 0xf0) {
        mask = 0x0f;
        n = 3;
        min = 0x800;
    } else {
        mask = 0x07;
        n = 4;
        min = 0x10000;
    }
    while (n-- != 0) {
        if (((unsigned char)**in & ~mask) != ((mask * 2) ^ 0xfe))
            return 0;
        *out <<= 6;
        *out += mask & *(*in)++;
        mask = 0x3f;
    }
    return *out >= min;
}
