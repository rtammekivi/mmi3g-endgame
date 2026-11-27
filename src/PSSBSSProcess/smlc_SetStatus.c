/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

int smlc_SetStatus(unsigned short status) __asm__("FUN_080c4300");

int smlc_SetStatus(unsigned short status)
{
    if (smlc.ev.type != 9 || !(smlc.flags & 8))
        return 1;
    if ((unsigned short)(status - 202) > 397)
        return 18;
    smlc.flags &= ~8;
    smlc.sess->status = status;
    return 0;
}
