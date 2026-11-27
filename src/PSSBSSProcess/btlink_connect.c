/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

int btlink_connect(struct btlink_chan *c, const char *addr)
{
    int ret = -1;
    struct bt_addr a;
    struct btlink_entry *e;

    if (c->f4 == 0 && addr != 0) {
        a = bt_str2addr(addr);
        e = btlink_findByAddr(&a);
        if (e && bt_respond(e->f10, 0) == 2) {
            c->f4 = 1;
            c->handle = e->f10;
            ret = 0;
            e->used = ret;
        }
    } else if (c->f4 == 1 || c->f4 == 2) {
        if (bt_disconnect(c->handle) == 2) {
            c->f4 = 1;
            ret = 0;
        }
    }
    return ret;
}
