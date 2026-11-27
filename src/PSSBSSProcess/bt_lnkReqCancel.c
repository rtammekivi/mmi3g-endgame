/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "bttimer.h"

struct bt_lnkReq {
    struct dl dl;
    char pad8[4];
    struct bt_lnk *lnk;
    unsigned char busy;
    char pad11[0xb];
    int f1c;
    char pad20[4];
    struct bt_timer tmr;
};

struct bt_hciOp {
    struct dl dl;
    unsigned char busy;
    char pad9[3];
    struct bt_lnk *lnk;
    unsigned char addr[6];
};

void bt_timerStop(struct bt_timer *t, int lock) __asm__("FUN_081e9984");
struct bt_hciOp *FUN_081f2b64(void);
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
void bt_hciKick(void) __asm__("FUN_081ebc34");

int bt_lnkReqCancel(struct bt_lnkReq *r) __asm__("FUN_081f0bd8");

int bt_lnkReqCancel(struct bt_lnkReq *r)
{
    struct bt_hciOp *op;
    int ret = 1;

    if (r->dl.next && r->dl.prev) {
        dl_unlink(&r->dl);
        bt_timerStop(&r->tmr, 1);
        if (r->lnk->f79 >= 4 && r->lnk->f79 <= 5) {
            op = FUN_081f2b64();
            op->lnk = 0;
            memcpy(op->addr, r->lnk->addr, 6);
            op->busy = 11;
        } else if (r->lnk->f7a == 1) {
            op = FUN_081f2b64();
            op->lnk = r->lnk;
            op->busy = 41;
            r->lnk->f7a = 0;
            r->lnk->f48 = r->f1c;
        } else
            goto done;
        dl_insertHead(&bt_glob.hq[1], &op->dl);
        bt_hciKick();
done:
        ret = 0;
    }
    return ret;
}
