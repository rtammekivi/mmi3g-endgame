/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppch.h"

int sppch_bind(unsigned char idx, unsigned char flag) __asm__("FUN_081e881c");
int sppch_l2Enable(void *l, int on) __asm__("FUN_081f3e80");

int sppch_enable(unsigned char idx, int on) __asm__("FUN_081e8858");

int sppch_enable(unsigned char idx, int on)
{
    void *l = sppch.ch[idx].f124;
    int ret;

    if (on) {
        sppch_bind(idx, 0);
        ret = sppch_l2Enable(l, 1);
        if (ret == 2)
            sppch.ch[idx].state = 5;
    } else {
        ret = sppch_l2Enable(l, 0);
        if (ret == 2)
            sppch.ch[idx].fc = 1;
    }
    return ret;
}
