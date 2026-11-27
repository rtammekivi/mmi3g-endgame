/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

int avrcp_connSetValues(struct avrcp_conn *c, struct avrcp_values v) __asm__("FUN_08209d64");

int avrcp_connSetValues(struct avrcp_conn *c, struct avrcp_values v)
{
    int ret = 0;
    unsigned char *buf;
    unsigned int i;
    unsigned int r;

    if (c == 0)
        ret = 11;
    else {
        buf = internStarRec_PAL_calloc(v.n, 2);
        if (buf != 0) {
            for (i = 0; i < v.n; i++) {
                buf[2 * i] = v.attrs[i];
                buf[2 * i + 1] = v.values[i];
            }
            r = avrcp_setValues(c, v.n, buf);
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
                ret = 0;
                c->nsetValues++;
                c->nsent++;
            }
            internStarRec_PAL_free(buf);
        } else
            ret = 13;
    }
    return ret;
}
