/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sbc.h"

void sbc_synthClear(void *p) __asm__("FUN_08218420");

void sbc_synthClear(void *p)
{
    bt_memset(p, 0, 0x7f8);
}
