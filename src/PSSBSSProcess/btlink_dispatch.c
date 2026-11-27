/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

struct btlink_event {
    unsigned type;
    void *data;
    int arg;
    int pad[3];
};


int bt_decode(void *in, void *out) __asm__("FUN_081e98cc");

void btlink_dispatch(unsigned type, void *in)
{
    unsigned char buf[28];
    struct btlink_event ev;
    struct btlink_listener *l;
    int i;

    bt_decode(in, buf);
    ev.type = type;
    switch (type) {
    case 34:
        ev.data = buf;
        ev.arg = btlink_arg;
        break;
    case 35:
        ev.data = buf;
        ev.arg = btlink_arg;
        break;
    case 36:
        ev.data = buf;
        ev.arg = btlink_arg;
        break;
    }
    for (i = 0, l = btlink_listeners; i < 2; i++, l++)
        if (l->used)
            l->callback(&ev, l->ctx);
}
