/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver.h"

int oppserver_closeIo(struct oppserver *self) __asm__("FUN_081e2b3c");

int oppserver_close(struct oppserver *self, void (*cb)(void *ctx, int status), void *ctx) __asm__("FUN_081e2bc4");

int oppserver_close(struct oppserver *self, void (*cb)(void *ctx, int status), void *ctx)
{
    int ret = 1;

    do {
        SCP_CHECK_SELF(self, 345, return 2)
    } while (oppserver_busy);
    bss_lock();
    if (oppserver_closeIo(self)) {
        cb(ctx, 0);
        ret = 0;
    }
    bss_unlock();
    return ret;
}
