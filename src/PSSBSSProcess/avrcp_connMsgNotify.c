/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

void avrcp_connMsgNotify(struct avrcp_conn *c)
{
    if (c->cb != 0 && c->msg.status != 0xff)
        c->cb(&c->msg, c->ctx);
    c->msg.status = 0xff;
}
