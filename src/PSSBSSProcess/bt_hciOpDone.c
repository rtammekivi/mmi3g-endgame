/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

struct bt_hciOp {
    char pad0[0x28];
    unsigned char f28;
    char pad29[3];
    void *f2c;
    unsigned char ev;
    unsigned char st;
    char pad32[2];
    void *p;
    char pad38;
    unsigned char f39;
};

struct bt_hciCur {
    char pad0[0x14];
    void *op;
};

extern struct bt_hciCur bt_hciCur __asm__("d_083d6dac");

void bt_hciOpDone(unsigned char ev, unsigned char st, unsigned char *p) __asm__("FUN_081ec09c");

void bt_hciOpDone(unsigned char ev, unsigned char st, unsigned char *p)
{
    struct bt_hciOp *t;
    int r;

    if (ev == 15 && bt_glob.f20ec != le16_get(p + 2))
        return;
    if (ev == 14 && bt_glob.f20ec != le16_get(p + 1))
        return;
    if (ev != 15 || p[0] != 0)
        bt_glob.f20ec = 0;
    ((struct bt_hciOp *)bt_hciCur.op)->f2c = 0;
    ((struct bt_hciOp *)bt_hciCur.op)->ev = ev;
    ((struct bt_hciOp *)bt_hciCur.op)->st = st;
    ((struct bt_hciOp *)bt_hciCur.op)->p = p;
    r = 3;
    t = bt_hciCur.op;
    if (t->f39 & 2) {
        if (ev == 15 && p[0] == 0)
            r = 2;
    } else if (ev == 15 && p[0] == 0 && t->f28 != 15)
        r = 2;
    bt_glob.f31 = 0;
    if (ev == 15)
        bt_glob.f31 = p[0];
    bt_glob.f164(r);
}
