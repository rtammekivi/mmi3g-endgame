/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

int avrcp_connConnect(struct avrcp_conn *c, const char *addr) __asm__("FUN_082099f8");

int avrcp_connConnect(struct avrcp_conn *c, const char *addr)
{
    int ret = 0;
    unsigned int r = 1;
    char a[8];

    if (c == 0)
        ret = 11;
    else {
        {
            unsigned int n = StarRec_PAL_strlen(addr);
            if (n >= sizeof(c->addr))
                n = sizeof(c->addr) - 1;
            StarRec_PAL_memcpy(c->addr, addr, n);
            c->addr[n] = 0;
        }
        bt_parseAddr(addr, a);
        c->active = r;
        r = avctp_connect(c, a);
        if (r != 2) {
            switch (r) {
            case 13:
                ret = 14;
                break;
            case 5:
                ret = 9;
                break;
            case 18:
                ret = 11;
                break;
            default:
                ret = 21;
                break;
            }
        } else {
            c->nconnect++;
            c->nsent++;
        }
    }
    return ret;
}
