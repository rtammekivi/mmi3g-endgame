/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppch.h"

unsigned char sppch_findL2(void *l) __asm__("FUN_081e925c");

unsigned char sppch_findL2(void *l)
{
    unsigned char i;

    for (i = 0; i < 2; i++)
        if (sppch.ch[i].f124 == l && sppch.ch[i].inuse == 1)
            return i;
    return 0xff;
}
