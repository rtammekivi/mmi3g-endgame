/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppch.h"

int sppch_rfBind(void *p, unsigned char flag) __asm__("FUN_081f86f8");

int sppch_bind(unsigned char idx, unsigned char flag) __asm__("FUN_081e881c");

int sppch_bind(unsigned char idx, unsigned char flag)
{
    sppch.ch[idx].f134 = sppch.ch[idx].f1a4;
    return sppch_rfBind(sppch.ch[idx].f12c, flag);
}
