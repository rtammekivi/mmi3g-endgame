/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

int smlc_Suspend(void) __asm__("FUN_080c4da4");

static __inline__ void smlc_Restart(void)
{
    unsigned short t = smlc.timeout;

    if (t <= 299)
        t = 512;
    smlc_StartTimer(t);
}

int smlc_Suspend(void)
{
    char st = smlc.state;

    if ((unsigned char)(st - 1) > 13)
        return 1;
    if (smlc.cb->mode != 2)
        smlc_Restart();
    else if (st != 14)
        smlc_Restart();
    smlc_Notify(14, 200);
    return (smlc.flags & 64) ? 2 : 0;
}
