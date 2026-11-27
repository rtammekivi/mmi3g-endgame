/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

void smlc_TimerStart(void *t) __asm__("FUN_080c714c");

void smlc_StartTimer(unsigned short timeout)
{
    if (smlc.flags & 32)
        return;
    smlc.timeout = timeout;
    smlc.flags |= 32;
    smlc.state = 14;
    smlc.flags &= ~8;
    smlc_TimerStart(smlc.wbx);
}
