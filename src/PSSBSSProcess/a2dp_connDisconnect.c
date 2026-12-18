/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_connDisconnect(struct a2dp_conn *c) __asm__("FUN_08203414");

int a2dp_connDisconnect(struct a2dp_conn *c)
{
    int ret = 0;
    unsigned int r;

    if (c == 0)
        ret = 11;
    else {
        c->ndisconnect++;
        c->nsent++;
        r = avdtp_disconnect(c);
        if (r != 2) {
            c->ndisconnect--;
            c->nsent--;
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
        }
    }
    return ret;
}
