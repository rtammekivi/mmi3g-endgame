/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

void *bt_os_memset(void *d, unsigned char c, int n) __asm__("FUN_081d5c7c");

void *bt_os_memset(void *d, unsigned char c, int n)
{
    return StarRec_PAL_memset(d, c, n);
}
