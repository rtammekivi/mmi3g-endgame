/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

void *bt_os_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");

void *bt_os_memcpy(void *d, const void *s, int n)
{
    return StarRec_PAL_memcpy(d, s, n);
}
