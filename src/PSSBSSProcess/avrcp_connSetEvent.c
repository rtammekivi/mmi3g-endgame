/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

unsigned int avrcp_connSetEvent(struct avrcp_conn *c, unsigned char event, int interval)
{
    unsigned int r;

    if (event < 1 || event > 8)
        r = 18;
    else {
        r = avrcp_registerEvent1(c, event, interval);
        if (r == 2)
            c->event = event;
    }
    return r;
}
