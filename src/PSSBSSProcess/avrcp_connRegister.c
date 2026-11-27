/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avrcpconn.h"

int avrcp_connRegister(struct avrcp_conn *c, int type) __asm__("FUN_08209948");

int avrcp_connRegister(struct avrcp_conn *c, int type)
{
    int uuid = 0;

    if (c == 0)
        return 11;
    if (c->registered == 1)
        return 2;
    if (type == 0)
        uuid = 0x110e;
    else if (type == 1)
        uuid = 0x110c;
    if (avctp_register(c, avrcp_connAvctpEvent, uuid) == 0) {
        c->registered = 1;
        return 0;
    }
    c->registered = 0;
    return 1;
}
