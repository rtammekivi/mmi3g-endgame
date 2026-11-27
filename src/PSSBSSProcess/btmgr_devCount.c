/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

unsigned char btmgr_devCount(void) __asm__("FUN_08202b94");

unsigned char btmgr_devCount(void)
{
    return btmgr.ndevs;
}
