/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

struct btlink_data_event {
    int type;
    void *data;
    unsigned len;
};

void btlink_chanData(struct btlink_chan *c, unsigned len, void *data)
{
    struct btlink_data_event ev;

    if (c->callback) {
        ev.type = 5;
        ev.len = len;
        ev.data = data;
        c->callback(&ev, c->ctx);
    }
}
