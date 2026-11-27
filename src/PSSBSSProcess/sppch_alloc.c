/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppch.h"

int sppch_alloc(unsigned char *out) __asm__("FUN_081e8450");

int sppch_alloc(unsigned char *out)
{
    unsigned char i;
    unsigned char idx = 2;

    for (i = 0; i < 2; i++)
        if (sppch.ch[i].inuse == 0) {
            idx = i;
            break;
        }
    if (idx <= 1) {
        *out = idx;
        sppch.ch[idx].inuse = 1;
        sppch.ch[*out].f8 = 0;
        sppch.ch[*out].fc = 0;
        sppch.ch[*out].f124 = 0;
        sppch.ch[*out].f129 = 0;
        return 0;
    }
    return 12;
}
