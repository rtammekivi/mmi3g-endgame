/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_connFree(struct a2dp_conn **pc) __asm__("FUN_082034cc");

int a2dp_connFree(struct a2dp_conn **pc)
{
    int ret = 0;

    if (pc == 0)
        ret = 11;
    else {
        if ((*pc)->state == 1) {
            a2dp_connRelease(*pc);
            ret = a2dp_connDestroy(*pc);
        }
        internStarRec_PAL_free(*pc);
        *pc = 0;
    }
    return ret;
}
