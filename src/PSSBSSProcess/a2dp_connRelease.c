/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_connRelease(struct a2dp_conn *c)
{
    int ret = 0;
    unsigned int r;

    if (c == 0)
        ret = 11;
    else {
        c->nrelease++;
        c->nsent++;
        r = avdtp_respond(c, 1);
        if (r != 2) {
            c->nrelease--;
            c->nsent--;
            switch (r) {
            case 13:
                ret = 14;
                break;
            case 1:
                ret = 1;
                break;
            case 17:
                ret = 12;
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
