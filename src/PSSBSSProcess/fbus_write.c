/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "fbus.h"

int fbusRfcomm_send(int handle, void *data, unsigned short len) __asm__("FUN_0820cc5c");
int bt_parseAddr(void *s, void *addr) __asm__("FUN_082022e4");
int fbusRfcomm_connect(int handle, void *addr) __asm__("FUN_0820caec");
int fbusRfcomm_disconnect(int handle) __asm__("FUN_0820cb7c");
int fbusRfcomm_cancel(int handle) __asm__("FUN_0820ccb0");

int fbus_write(struct bt_ioh *h, void *arg) __asm__("FUN_081dd904");

int fbus_write(struct bt_ioh *h, void *arg)
{
    int ret = 1;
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
        ret = -1;
        if (fbusRfcomm_send(c->handle, m->data, m->len) == 0)
            ret = m->len;
        break;
    case 1:
        if (bt_parseAddr(m->data, addr) != 0 || fbusRfcomm_connect(c->handle, addr) != 0)
            ret = -1;
        break;
    case 2:
        if (fbusRfcomm_disconnect(c->handle) != 0)
            ret = -1;
        break;
    case 3:
        if (fbusRfcomm_cancel(c->handle) != 0)
            ret = -1;
        break;
    }
    return ret;
}
