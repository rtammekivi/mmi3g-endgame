/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_connStartReject(struct a2dp_conn *c) __asm__("FUN_08203358");

int a2dp_connStartReject(struct a2dp_conn *c)
{
    int ret = 0;
    unsigned int r;

    if (c == 0)
        ret = 11;
    else {
        c->nstartRsp++;
        c->nsent++;
        r = a2dp_mediaStartRsp(&c->media, 0x81);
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
