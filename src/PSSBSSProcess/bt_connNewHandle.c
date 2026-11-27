/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

unsigned short bt_connFind(unsigned short h) __asm__("FUN_081eb864");

void bt_connNewHandle(unsigned short *h) __asm__("FUN_081eb8c4");

void bt_connNewHandle(unsigned short *h)
{
    int busy = 1;
    unsigned short v = *h & 0xfff;

    do {
        v--;
        if (v > 0xeff)
            v = 0xeff;
        busy &= -(bt_connFind(v) != 0xffff);
    } while (busy);
    *h = v & *h & 0xf000;
}
