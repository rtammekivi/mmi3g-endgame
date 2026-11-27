/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

extern const char avrcp_unsupportedIdFmt[] __asm__("s_083900b0");

int avrcp_connGetAttrText(struct avrcp_conn *c, unsigned int n, int *ids) __asm__("FUN_0820a0d8");

int avrcp_connGetAttrText(struct avrcp_conn *c, unsigned int n, int *ids)
{
    int ret = 0;
    int mask;
    unsigned int i;
    int id;
    unsigned int r;
    unsigned char status;
    char buf[256];

    if (c == 0)
        ret = 11;
    else {
        mask = 0;
        for (i = 0; i < n; i++) {
            id = ids[i];
            if (id == 1)
                mask |= 1;
            else if (id == 2)
                mask |= 2;
            else if (id == 3)
                mask |= 4;
            else if (id == 4)
                mask |= 8;
            else {
                StarRec_PAL_sprintf(buf, avrcp_unsupportedIdFmt, id);
                if (c != 0) {
                    status = c->msg.status;
                    c->msg.status = 50;
                    c->msg.text = buf;
                    avrcp_connMsgNotify(c);
                    c->msg.status = status;
                }
            }
        }
        r = avrcp_getAttrText(c, mask);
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
            c->ngetAttrText++;
            c->nsent++;
            ret = 0;
        }
    }
    return ret;
}
