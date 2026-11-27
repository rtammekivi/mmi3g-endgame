/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_pinOp {
    struct dl dl;
    unsigned char busy;
    char pad9[3];
    struct bt_lnk *lnk;
    unsigned char addr[6];
    unsigned char pin[16];
    char pad26[2];
    unsigned char len;
};

struct bt_pinOp *FUN_081f2b64(void);
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_hciKick(void) __asm__("FUN_081ebc34");

int bt_lnkPinReply(struct bt_lnk *l, unsigned char *pin, unsigned char len, unsigned char x) __asm__("FUN_081f08ec");

int bt_lnkPinReply(struct bt_lnk *l, unsigned char *pin, unsigned char len, unsigned char x)
{
    struct bt_pinOp *op;

    if (l == 0)
        return 18;
    if (bt_glob.hciState > 1)
        return 22;
    if ((unsigned char)(l->used - 1) > 2 || (unsigned char)(l->f79 - 4) > 1)
        return 1;
    op = FUN_081f2b64();
    if (op == 0)
        return 12;
    memcpy(op->addr, l->addr, 6);
    if (pin) {
        if (len < 1 || len > 16)
            return 18;
        op->len = len;
        op->lnk = l;
        bt_memcpy(op->pin, pin, len);
        l->f7c = x;
    } else {
        op->lnk = (struct bt_lnk *)pin;
        l->f79 = (unsigned char)(int)pin;
    }
    op->busy = 11;
    dl_insertTail(&bt_glob.hq[1], &op->dl);
    bt_hciKick();
    return 2;
}
