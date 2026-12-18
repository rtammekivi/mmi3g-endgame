/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_connConnect(struct a2dp_conn *c, const char *addr, const char *name) __asm__("FUN_08203000");

int a2dp_connConnect(struct a2dp_conn *c, const char *addr, const char *name)
{
    int ret = 0;
    unsigned int r;
    char a[8];

    if (c == 0)
        ret = 11;
    else {
        StarRec_PAL_strcpy(c->name, name);
        {
            unsigned int n = StarRec_PAL_strlen(addr);
            if (n >= sizeof(c->addr))
                n = sizeof(c->addr) - 1;
            StarRec_PAL_memcpy(c->addr, addr, n);
            c->addr[n] = 0;
        }
        bt_parseAddr(addr, a);
        c->nconnect++;
        c->nsent++;
        r = avdtp_connect(c, a);
        if (r != 2) {
            c->nconnect--;
            c->nsent--;
            switch (r) {
            case 5:
                ret = 9;
                break;
            case 1:
                ret = 1;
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
