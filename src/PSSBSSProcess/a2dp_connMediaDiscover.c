/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_connMediaDiscover(struct a2dp_conn *c) __asm__("FUN_08203220");

int a2dp_connMediaDiscover(struct a2dp_conn *c)
{
    int ret = 0;
    unsigned int r;

    if (c == 0)
        ret = 11;
    else {
        c->nmediaCmd++;
        c->nsent++;
        r = a2dp_mediaCmd(&c->media, 0x81, 1);
        if (r != 2) {
            c->nmediaCmd--;
            c->nsent--;
            switch (r) {
            case 13:
                ret = 14;
                break;
            case 1:
                ret = 1;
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
