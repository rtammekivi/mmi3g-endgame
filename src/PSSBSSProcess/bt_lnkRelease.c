/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_lnkConnected(struct bt_lnk *l) __asm__("FUN_081eeb18");

int bt_lnkRelease(struct dl *r, struct bt_lnk *l, unsigned char op, int x) __asm__("FUN_081f0674");

int bt_lnkRelease(struct dl *r, struct bt_lnk *l, unsigned char op, int x)
{
    int force;
    int disc;
    int none;

    switch (op) {
    case 5:
    case 19:
    case 20:
    case 21:
    case 26:
    case 41:
        break;
    default:
        return 18;
    }
    if (l == 0 || (r == 0 && x == 0) || (r && !dl_contains(&l->regs, r)))
        return 1;
    l->pad75 = op;
    if (!dl_contains(&bt_glob.hq[1], &l->dl) && (unsigned char)(l->used - 1) <= 1)
        return 19;
    if (r)
        dl_unlink(r);
    force = x == 1;
    disc = op == 21;
    if (!(force | disc) && l->regs.next != &l->regs)
        return 0;
    l->f74 = 1;
    if (bt_glob.hciState > 1)
        return 0;
    none = l->nch == 0;
    if ((none | disc) || (0, force) > 0)
        bt_lnkConnected(l);
    return 0;
}
