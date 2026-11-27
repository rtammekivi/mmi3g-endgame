/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver.h"

static inline int oppserver_sendContinue(struct oppserver *self)
{
    int ok = 0;
    struct oppserver_msg msg;

    do {
        SCP_CHECK_SELF(self, 514, return 0)
    } while (oppserver_busy);
    msg.type = 3;
    if (io_write(self->io, &msg, 0) == 1)
        ok = 1;
    return ok;
}

int oppserver_continue(struct oppserver *self, void (*cb)(void *ctx, int status), void *ctx) __asm__("FUN_081e2a18");

int oppserver_continue(struct oppserver *self, void (*cb)(void *ctx, int status), void *ctx)
{
    int ret = 1;

    do {
        SCP_CHECK_SELF(self, 289, return 2)
    } while (oppserver_busy);
    do {
        if (cb == 0) {
            internStarRec_PAL_assert(0, opp_file, 290, scp_msgContinueCb);
            return 2;
        }
    } while (oppserver_busy);
    bss_lock();
    if (oppserver_sendContinue(self)) {
        cb(ctx, 0);
        ret = 0;
    }
    bss_unlock();
    return ret;
}
