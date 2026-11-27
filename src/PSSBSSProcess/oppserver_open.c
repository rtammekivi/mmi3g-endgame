/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver.h"

struct opp_io_config {
    void (*callback)(void *ev, struct oppserver *self);
    struct oppserver *ctx;
};

void *io_open(const char *path, void *config) __asm__("FUN_081d8018");
void oppserver_event(void *ev, struct oppserver *self) __asm__("FUN_081e2fd0");

int oppserver_open(struct oppserver *self) __asm__("FUN_081e2858");

int oppserver_open(struct oppserver *self)
{
    int ret = 0;
    struct opp_io_config cfg;

    do {
        SCP_CHECK_SELF(self, 414, return 0)
    } while (oppserver_busy);
    cfg.callback = oppserver_event;
    cfg.ctx = self;
    self->io = io_open("/dev/bt/opp/", &cfg);
    if (self->io)
        ret = 1;
    return ret;
}
