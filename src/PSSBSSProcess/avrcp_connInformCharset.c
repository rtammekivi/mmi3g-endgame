/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

struct avrcp_charsets {
    unsigned char count;
    unsigned short *charsets;
};

int avrcp_connInformCharset(struct avrcp_conn *c, struct avrcp_charsets cs) __asm__("FUN_08209fd4");

int avrcp_connInformCharset(struct avrcp_conn *c, struct avrcp_charsets cs)
{
    int ret = 0;
    unsigned int r;

    if (c == 0)
        ret = 11;
    else {
        r = avrcp_informCharset(c, cs.count, cs.charsets);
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
            c->nregisterEvent++;
            c->nsent++;
        }
    }
    return ret;
}
