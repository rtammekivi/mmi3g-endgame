/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_tmoReq {
    struct dl dl;
    void (*cb)(void *ev);
};

struct bt_tmoTmr {
    char pad0[0x8];
    struct bt_tmoReq *req;
};

int bt_lnkReqCancel(struct bt_tmoReq *r) __asm__("FUN_081f0bd8");

void bt_lnkReqTimeout(struct bt_tmoTmr *t) __asm__("FUN_081f3710");

void bt_lnkReqTimeout(struct bt_tmoTmr *t)
{
    struct bt_tmoReq *r = t->req;

    bt_lnkReqCancel(r);
    bt_glob.f30 = 41;
    bt_glob.req = r;
    r->cb(&bt_glob.f30);
}
