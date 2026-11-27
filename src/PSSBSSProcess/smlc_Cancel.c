/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

int smlc_Cancel(void) __asm__("FUN_080c4660");

int smlc_Cancel(void)
{
    if (!(smlc.flags & 8))
        return 1;
    if ((unsigned char)(smlc.ev.type - 1) > 1)
        return 1;
    smlc.ev.type = 0;
    smlc.flags &= ~8;
    smlc.mode &= ~0x11;
    smlc_Notify(14, 200);
    return 0;
}
