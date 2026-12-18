/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_connSendMsg(struct a2dp_conn *c, void *p, int b) __asm__("FUN_082030b0");

int a2dp_connSendMsg(struct a2dp_conn *c, void *p, int b)
{
    int ret = 0;
    unsigned int r;
    struct a2dp_connMsg msg;

    if (c == 0)
        ret = 11;
    else {
        msg.tl = *avdtp_nextLabel(c);
        msg.p = p;
        msg.b1 = b;
        c->nsignalMsg++;
        c->nsent++;
        r = avdtp_signalMsg(c, &msg, 0);
        if (r != 2) {
            c->nsignalMsg--;
            c->nsent--;
            switch (r) {
            case 13:
                ret = 14;
                break;
            case 1:
                ret = 1;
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
