/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver.h"

extern const char scp_msgRejectCb[] __asm__("s_08386bc4");

struct oppserver_addrmsg {
    int type;
    const char *address;
};

static inline int oppserver_sendReject(struct oppserver *self, const char *const address)
{
    int ok = 0;
    struct oppserver_addrmsg msg;

    do {
        SCP_CHECK_SELF(self, 466, return 0)
    } while (oppserver_busy);
    do {
        if (*address == 0) {
            internStarRec_PAL_assert(0, opp_file, 467, scp_msgAddrEmpty);
            return 0;
        }
    } while (oppserver_busy);
    msg.type = 1;
    msg.address = address;
    if (io_write(self->io, &msg, 0) == 1)
        ok = 1;
    return ok;
}

int oppserver_reject(const char *const address, void (*cb)(void *ctx, int status), void *ctx) __asm__("FUN_081e2c70");

int oppserver_reject(const char *const address, void (*cb)(void *ctx, int status), void *ctx)
{
    int ret = 1;
    struct oppserver *self;

    do {
        SCP_CHECK_STR(address, 240, scp_msgAddrNull, scp_msgAddrEmpty, return 2)
    } while (oppserver_busy);
    do {
        SCP_CHECK_PTR(cb, 241, scp_msgRejectCb, return 2)
    } while (oppserver_busy);
    bt_strToAddr(address);
    self = oppserver_new();
    if (self) {
        bss_lock();
        if (oppserver_open(self) && oppserver_sendReject(self, address)) {
            cb(ctx, 0);
            ret = 0;
        }
        oppserver_closeIo(self);
        oppserver_delete(self);
        bss_unlock();
    }
    return ret;
}
