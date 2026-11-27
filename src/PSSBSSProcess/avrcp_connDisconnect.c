/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

int avrcp_connDisconnect(struct avrcp_conn *c) __asm__("FUN_0820a03c");

int avrcp_connDisconnect(struct avrcp_conn *c)
{
    int ret = 0;
    unsigned int r;

    if (c == 0)
        ret = 11;
    else {
        r = avctp_disconnect(c);
        if (r != 2) {
            switch (r) {
            case 17:
                ret = 12;
                break;
            case 13:
                ret = 14;
                break;
            case 18:
                ret = 11;
                break;
            default:
                ret = 21;
                break;
            }
        } else {
            c->ndisconnect++;
            c->nsent++;
        }
    }
    return ret;
}
