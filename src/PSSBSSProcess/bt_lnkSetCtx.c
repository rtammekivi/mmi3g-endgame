/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_ctxReq {
    char pad0[0x68];
    void *ctx;
};

int FUN_081f300c(struct bt_ctxReq *r);

int bt_lnkSetCtx(void *ctx, struct bt_ctxReq *r) __asm__("FUN_081f09d0");

int bt_lnkSetCtx(void *ctx, struct bt_ctxReq *r)
{
    int ret;

    if (r == 0)
        ret = 18;
    else if (bt_glob.hciState > 1)
        ret = 22;
    else {
        r->ctx = ctx;
        ret = FUN_081f300c(r);
    }
    return ret;
}
