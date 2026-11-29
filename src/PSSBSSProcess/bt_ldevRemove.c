/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_ldevEv {
    unsigned char code;
    struct bt_reg *reg;
    union {
        struct bt_ldev *dev;
    } u;
    char pad[20];
};

struct bt_ldev *bt_ldevFind(unsigned char *addr) __asm__("FUN_081ef764");

int bt_ldevRemove(unsigned char *addr) __asm__("FUN_081ef7b0");

static inline void bt_ldevNotify(struct bt_ldev *d, unsigned char code)
{
    struct bt_ldevEv ev;

    if (bt_ldevReg.reg) {
        ev.u.dev = d;
        ev.code = code;
        ev.reg = bt_ldevReg.reg;
        bt_ldevReg.reg->cb(&ev);
    }
}

int bt_ldevRemove(unsigned char *addr)
{
    struct bt_ldev *d;
    int ret = 18;

    if (addr) {
        ret = 13;
        d = bt_ldevFind(addr);
        if (d) {
            bt_ldevNotify(d, 0x3e);
            ret = 0;
            dl_unlink(&d->dl);
            dl_insertTail(&bt_ldevFree, &d->dl);
        }
    }
    return ret;
}
