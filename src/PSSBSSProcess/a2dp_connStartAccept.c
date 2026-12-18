/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_connStartAccept(struct a2dp_conn *c, const char *name) __asm__("FUN_082032e0");

int a2dp_connStartAccept(struct a2dp_conn *c, const char *name)
{
    int ret = 0;
    unsigned int r;

    if (c == 0)
        ret = 11;
    else {
        StarRec_PAL_strcpy(c->name, name);
        c->nstartRsp++;
        c->nsent++;
        r = a2dp_mediaStartRsp(&c->media, 0);
        if (r != 2) {
            c->nstartRsp--;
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
