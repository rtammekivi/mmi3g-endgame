/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

int avrcp_connFree(struct avrcp_conn **pc) __asm__("FUN_082098e8");

int avrcp_connFree(struct avrcp_conn **pc)
{
    int ret = 0;
    int r;

    if (pc == 0)
        ret = 11;
    else if ((*pc)->registered == 1) {
        r = avctp_unregister(*pc);
        if (r == 0)
            (*pc)->registered = 0;
        else if (r == 5)
            ret = 9;
        else
            ret = 11;
    }
    internStarRec_PAL_free(*pc);
    *pc = 0;
    return ret;
}
