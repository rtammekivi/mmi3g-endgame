/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

int a2dp_connDestroy(struct a2dp_conn *c)
{
    int ret = 0;

    if (c == 0)
        ret = 11;
    else if (c->state != 1)
        ret = 15;
    else {
        switch (avdtp_close(c)) {
        case 5:
            ret = 9;
            break;
        default:
            ret = 11;
            break;
        case 0:
            c->state = 0;
            internStarRec_PAL_free(c->buf->data);
            c->buf->data = 0;
            internStarRec_PAL_free(c->buf);
            c->buf = 0;
            break;
        }
    }
    return ret;
}
