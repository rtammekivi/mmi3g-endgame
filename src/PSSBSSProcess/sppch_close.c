/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-optimize-sibling-calls */
#include "sppch.h"

int sppch_disconnect(unsigned char idx) __asm__("FUN_081e86ec");

int sppch_close(unsigned char idx) __asm__("FUN_081e87b0");

int sppch_close(unsigned char idx)
{

    if (idx > 1)
        return 18;
    if (sppch.ch[idx].state == 0)
        return 1;
    if ((unsigned char)(sppch.ch[idx].state - 2) <= 3) {
        sppch.ch[idx].evt.type = 2;
        sppch.ch[idx].evt.fc = 0;
        sppch.ch[idx].evt.f10 = 0;
        sppch.ch[idx].evt.idx = idx;
        sppch.ch[idx].evt.f14.i = sppch.ch[idx].f1a4;
    }
    return sppch_disconnect(idx);
}
