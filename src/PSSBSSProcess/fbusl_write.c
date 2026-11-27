/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "fbus.h"

int fbusL2cap_send(int handle, void *data, unsigned short len) __asm__("FUN_0820d3c4");
int bt_parseAddr(void *s, void *addr) __asm__("FUN_082022e4");
int fbusL2cap_connect(int handle, void *addr) __asm__("FUN_0820d2d8");
int fbusL2cap_disconnect(int handle) __asm__("FUN_0820d35c");
int fbusL2cap_cancel(int handle) __asm__("FUN_0820d43c");

int fbusl_write(struct bt_ioh *h, void *arg) __asm__("FUN_081ddacc");

int fbusl_write(struct bt_ioh *h, void *arg)
{
    struct fbus_cb *c;
    unsigned char addr[8];
    struct fbus_msg *m;

    if (h == 0)
        return -1;
    if (arg == 0)
        return -1;
    c = h->handler;
    m = arg;
    switch (m->type) {
    case 0:
        if (fbusL2cap_send(c->handle, m->data, m->len) == 0)
            return m->len;
        break;
    case 1:
        if (bt_parseAddr(m->data, addr) == 0 && fbusL2cap_connect(c->handle, addr) == 0)
            return 1;
        break;
    case 2:
        if (fbusL2cap_disconnect(c->handle) == 0)
            return 1;
        break;
    case 3:
        if (fbusL2cap_cancel(c->handle) == 0)
            return 1;
        break;
    default:
        return -1;
    }
    return -1;
}
