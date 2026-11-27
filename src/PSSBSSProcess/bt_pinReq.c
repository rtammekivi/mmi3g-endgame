/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_pinOp {
    struct dl dl;
    unsigned char busy;
    char pad9[3];
    struct bt_lnk *lnk;
    unsigned char addr[6];
};

struct bt_pinOp *bt_pinOpAlloc(void) __asm__("FUN_081f2b64");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void dl_insertHead(struct dl *h, struct dl *n) __asm__("FUN_081ea130");
struct bt_lnk *bt_lnkByAddr(unsigned char *addr) __asm__("FUN_081edfe8");
void bt_hciKick(void) __asm__("FUN_081ebc34");

void bt_pinReq(int ev, unsigned char *addr) __asm__("FUN_081f2b98");

void bt_pinReq(int ev, unsigned char *addr)
{
    struct bt_pinOp *op = bt_pinOpAlloc();
    struct bt_lnk *l;

    bt_memcpy(op->addr, addr, 6);
    op->busy = 10;
    dl_insertHead(&bt_glob.hq[1], &op->dl);
    l = bt_lnkByAddr(addr);
    op->lnk = 0;
    if (l) {
        if (l->f79 == 2)
            l->f79 = 3;
        op->lnk = l;
    }
    bt_hciKick();
}
