/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

void Lex_ReadBits(const unsigned char **pos, unsigned short *bits, const unsigned short *table)
{
    unsigned char c;

    *bits = 0;
    for (;;) {
        c = *(*pos)++;
        *bits |= table[c & 0x7f];
        if (c & 0x80)
            break;
        table += 128;
    }
}
