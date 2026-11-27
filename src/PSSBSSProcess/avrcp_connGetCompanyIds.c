/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

int avrcp_connGetCompanyIds(struct avrcp_conn *c) __asm__("FUN_08209bd4");

int avrcp_connGetCompanyIds(struct avrcp_conn *c)
{
    int ret = 0;
    unsigned int r;

    if (c == 0)
        ret = 11;
    else {
        r = avrcp_getCapabilities(c, 2);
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
            c->ncompanyIds++;
            c->nsent++;
        }
    }
    return ret;
}
