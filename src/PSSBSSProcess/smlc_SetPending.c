/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

int smlc_SetPending(unsigned short id, void *data) __asm__("FUN_080c4b88");

int smlc_SetPending(unsigned short id, void *data)
{
    int ret;

    if ((unsigned short)(id - 100) > 499)
        return 18;
    ret = 1;
    if (smlc.pending == 0 && (smlc.flags & 8)) {
        ret = data ? 2 : 0;
        smlc.flags &= ~8;
        smlc.pending = id;
        smlc.pendingData = data;
        smlc_Notify(14, 200);
    }
    return ret;
}
