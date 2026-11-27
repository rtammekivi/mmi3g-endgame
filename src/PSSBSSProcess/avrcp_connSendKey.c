/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

int avrcp_connSendKey(struct avrcp_conn *c, unsigned short *key) __asm__("FUN_08209b70");

int avrcp_connSendKey(struct avrcp_conn *c, unsigned short *key)
{
    int ret = 0;
    unsigned int r;

    if (c == 0)
        ret = 11;
    else {
        r = avctp_sendKey(c, *key);
        if (r != 2) {
            switch (r) {
            case 12:
                ret = 13;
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
        } else {
            c->nkey++;
            c->nsent++;
        }
    }
    return ret;
}
