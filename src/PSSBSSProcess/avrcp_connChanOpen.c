/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

int avrcp_connChanOpen(struct avrcp_conn *c) __asm__("FUN_08209aa0");

int avrcp_connChanOpen(struct avrcp_conn *c)
{
    int ret = 0;
    unsigned int r = 1;

    if (c == 0)
        ret = 11;
    else {
        c->active = r;
        r = avrcp_chanOpen(&c->chan, 1);
        if (r != 2) {
            switch (r) {
            case 13:
                ret = 14;
                break;
            case 11:
                ret = 3;
                break;
            case 18:
                ret = 11;
                break;
            default:
                ret = 21;
                break;
            }
        } else {
            c->nchanOpen++;
            c->nsent++;
        }
    }
    return ret;
}
