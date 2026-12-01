/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_lnk *bt_lnkByAddr(unsigned char *addr) __asm__("FUN_081edfe8");
struct bt_lnk *bt_lnkAlloc(void) __asm__("FUN_081ee054");
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
void bt_hciKick(void) __asm__("FUN_081ebc34");

extern struct dl bt_hq1 __asm__("d_083d6d74");
int bt_lnkConnect(struct bt_reg *reg, unsigned char *addr, unsigned char *page, struct bt_lnk **out) __asm__("FUN_081f0514");

int bt_lnkConnect(struct bt_reg *reg, unsigned char *addr, unsigned char *page, struct bt_lnk **out)
{
    struct bt_lnk *l;
    unsigned char st;
    unsigned char rs;

    if (reg == 0 || reg->cb == 0 || out == 0 || addr == 0 || reg->dl.next)
        return 1;
    if (bt_glob.hciState > 1)
        return 22;
    l = bt_lnkByAddr(addr);
    if (l) {
        st = l->f73;
        if (st)
            return 20;
        if (l->used > 3)
            return 19;
        *out = l;
        dl_insertTail(&l->regs, &reg->dl);
        l->f74 = st;
        return l->used == 3 ? 0 : 2;
    }
    l = bt_lnkAlloc();
    if (l == 0)
        return 12;
    *out = l;
    dl_insertTail(&l->regs, &reg->dl);
    l->used = 1;
    bt_glob.f2018[0]++;
    if (page)
        memcpy(&l->psr, page, 4);
    else {
        l->clkoff = 0;
        l->psm = 0;
        l->psr = 1;
    }
    memcpy(l->addr, addr, 6);
    l->busy = 5;
    l->f73 = 0;
    l->role = 0;
    rs = bt_glob.f178;
    if (rs)
        rs = 1;
    l->roleSw = rs;
    dl_insertTail(&bt_hq1, &l->dl);
    bt_hciKick();
    return 2;
}
