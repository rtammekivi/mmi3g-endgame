/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_ldevEv {
    unsigned char type;
    char pad1[3];
    struct bt_reg *reg;
    union { struct bt_ldev *p; } dev;
    char padc[0x14];
};

struct bt_ldevInfo {
    char pad0[8];
    int f8;
    char padc[0x14];
};

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
struct bt_ldev *bt_ldevFind(unsigned char *addr) __asm__("FUN_081ef764");
int bt_ldevRemove(unsigned char *addr) __asm__("FUN_081ef7b0");
int FUN_081f0de8(unsigned char *addr, struct bt_ldevInfo *info);

int bt_ldevAdd(struct bt_ldev *src, struct bt_ldev **out) __asm__("FUN_081ef818");

int bt_ldevAdd(struct bt_ldev *src, struct bt_ldev **out)
{
    struct bt_ldevEv ev;
    struct bt_ldevInfo info;
    struct bt_ldev *d;

    if (src == 0)
        return 18;
    if (bt_ldevFind(src->addr))
        return 1;
    if (bt_ldevFree.next != &bt_ldevFree)
        d = (struct bt_ldev *)dl_removeHead(&bt_ldevFree);
    else
        d = 0;
    if (d == 0) {
        for (d = (struct bt_ldev *)bt_ldevs.prev; d != (struct bt_ldev *)&bt_ldevs;
             d = (struct bt_ldev *)d->dl.prev)
            if (!(d->flags & 6) && d->f20 == 0 && bt_ldevRemove(d->addr) == 0) {
                if (bt_ldevFree.next != &bt_ldevFree)
                    d = (struct bt_ldev *)dl_removeHead(&bt_ldevFree);
                else
                    d = 0;
                break;
            }
        if (d == (struct bt_ldev *)&bt_ldevs) {
            for (d = (struct bt_ldev *)bt_ldevs.prev; d != (struct bt_ldev *)&bt_ldevs;
                 d = (struct bt_ldev *)d->dl.prev)
                if (d->f20 == 0 && bt_ldevRemove(d->addr) == 0) {
                    if (bt_ldevFree.next != &bt_ldevFree)
                        d = (struct bt_ldev *)dl_removeHead(&bt_ldevFree);
                    else
                        d = 0;
                    break;
                }
            if (d == (struct bt_ldev *)&bt_ldevs)
                return 12;
        }
    }
    memcpy(d, src, 48);
    dl_insertHead(&bt_ldevs, &d->dl);
    d->f20 = 0;
    d->rank.prev = 0;
    d->rank.next = 0;
    if (FUN_081f0de8(src->addr, &info) == 0) {
        d->flags = 2;
        if (info.f8)
            d->flags = 6;
    }
    if (bt_ldevReg.reg) {
        ev.dev.p = d;
        ev.type = 61;
        ev.reg = bt_ldevReg.reg;
        bt_ldevReg.reg->cb(&ev);
    }
    {
        register int z __asm__("r0") = 0;
        if (out)
            *out = d;
        return z;
    }
}
