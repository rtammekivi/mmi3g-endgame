/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

int avrcp_connUnregister(struct avrcp_conn *c) __asm__("FUN_082099ac");

int avrcp_connUnregister(struct avrcp_conn *c)
{
    int ret = 0;

    if (c == 0)
        ret = 11;
    else if (c->registered != 1)
        ret = 15;
    else {
        switch (avctp_unregister(c)) {
        case 5:
            ret = 9;
            break;
        default:
            ret = 11;
            break;
        case 0:
            c->registered = 0;
            break;
        }
    }
    return ret;
}
