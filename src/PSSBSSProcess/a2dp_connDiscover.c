/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_connDiscover(struct a2dp_conn *c) __asm__("FUN_08202fa4");

int a2dp_connDiscover(struct a2dp_conn *c)
{
    int ret = 0;
    unsigned int r;

    if (c == 0)
        ret = 11;
    else {
        c->ncmds++;
        c->nsent++;
        r = avdtp_signal(c, 0x81, 1);
        if (r != 2) {
            c->ncmds--;
            c->nsent--;
            switch (r) {
            case 17:
                ret = 12;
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
