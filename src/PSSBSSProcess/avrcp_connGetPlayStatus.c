/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

int avrcp_connGetPlayStatus(struct avrcp_conn *c) __asm__("FUN_08209ed0");

int avrcp_connGetPlayStatus(struct avrcp_conn *c)
{
    int ret = 0;
    unsigned int r;

    if (c == 0)
        ret = 11;
    else {
        r = avrcp_getPlayStatus(c);
        if (r != 2) {
            switch (r) {
            case 13:
                ret = 15;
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
            c->ngetPlayStatus++;
            c->nsent++;
        }
    }
    return ret;
}
