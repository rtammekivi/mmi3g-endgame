/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

unsigned short bt_os_rand16(void) __asm__("FUN_081d5be4");

unsigned short bt_os_rand16(void)
{
    unsigned short r;

    r = StarRec_PAL_rand() << 8;
    r += StarRec_PAL_rand();
    return r;
}
