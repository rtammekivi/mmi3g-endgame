/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-reorder-blocks -fno-strict-aliasing -fno-gcse */
#include "dun.h"

int dun_differ(int a, int b) __asm__("FUN_081d0b04");

int dun_differ(int a, int b)
{
    int r;

    if (a == b)
        r = 0;
    else
        r = 1;
    return r;
}
