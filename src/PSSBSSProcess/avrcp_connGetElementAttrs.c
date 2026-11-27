/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

int avrcp_connGetElementAttrs(struct avrcp_conn *c, struct avrcp_attrSel sel) __asm__("FUN_08209e24");

int avrcp_connGetElementAttrs(struct avrcp_conn *c, struct avrcp_attrSel sel)
{
    int ret = 0;
    int mask = 0;
    unsigned int r;

    if (c == 0)
        ret = 11;
    else {
        if (sel.title == 1)
            mask = 1;
        if (sel.artist == 1)
            mask |= 2;
        if (sel.album == 1)
            mask |= 4;
        if (sel.number == 1)
            mask |= 8;
        if (sel.total == 1)
            mask |= 16;
        if (sel.genre == 1)
            mask |= 32;
        if (sel.time == 1)
            mask |= 64;
        if (mask == 0)
            mask = 127;
        r = avrcp_getElementAttrs(c, mask);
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
            c->ngetElementAttrs++;
            c->nsent++;
            ret = 0;
        }
    }
    return ret;
}
