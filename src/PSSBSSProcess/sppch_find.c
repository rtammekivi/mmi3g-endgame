/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppch.h"

unsigned char sppch_find(void *h, void *x) __asm__("FUN_081e8c18");

unsigned char sppch_find(void *h, void *x)
{
    unsigned char i;

    for (i = 0; i < 2; i++)
        if (sppch.ch[i].f1a4 == h && sppch.ch[i].inuse == 1)
            return i;
    return 0xff;
}
