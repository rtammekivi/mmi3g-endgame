/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_pinOp {
    struct dl dl;
    unsigned char busy;
    char pad9[3];
    struct bt_lnk *lnk;
    unsigned char addr[6];
};

struct bt_lnk *bt_lnkByAddr(unsigned char *addr) __asm__("FUN_081edfe8");
struct bt_pinOp *bt_pinOpAlloc(void) __asm__("FUN_081f2b64");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void dl_insertHead(struct dl *h, struct dl *n) __asm__("FUN_081ea130");
void bt_hciKick(void) __asm__("FUN_081ebc34");
void bt_ldevEvent(void) __asm__("FUN_081efbcc");

void bt_hciKeyReqEvent(int ev, unsigned char *addr) __asm__("FUN_081f2c0c");

void bt_hciKeyReqEvent(int ev, unsigned char *addr)
{
    struct bt_lnk *l = bt_lnkByAddr(addr);
    struct bt_pinOp *op;

    if (l) {
        if (bt_glob.f170) {
            if (l->f79 == 5)
                return;
            if (l->f79 == 3)
                l->f79 = 4;
            else
                l->f79 = 5;
            bt_glob.f30 = 43;
            bt_glob.req = l;
            bt_glob.f34 = bt_glob.f170;
            bt_glob.f31 = 0;
            bt_ldevEvent();
            ((struct bt_reg *)bt_glob.f170)->cb(&bt_glob.f30);
            bt_hciKick();
            return;
        }
        l->f79 = 0;
    }
    op = bt_pinOpAlloc();
    op->lnk = 0;
    bt_memcpy(op->addr, addr, 6);
    op->busy = 11;
    dl_insertHead(&bt_glob.hq[1], &op->dl);
    bt_hciKick();
}
