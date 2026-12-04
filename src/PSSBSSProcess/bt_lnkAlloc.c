/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");

struct bt_lnk *bt_lnkAlloc(void) __asm__("FUN_081ee054");

struct bt_lnk *bt_lnkAlloc(void)
{
    unsigned int i = 0;
    unsigned int j = 0;
    struct bt_lnk *l;
    struct dl *d;

    for (;;) {
        if (!bt_glob.lnk[i].used) {
            l = &bt_glob.lnk[i];
            d = &l->dl;
            bt_memset(l, 0, sizeof(*l));
            l->pktType = 0xcc18;
            l->regs.next = l->regs.prev = &l->regs;
            l->q8c.next = l->q8c.prev = &l->q8c;
            l->qa0.next = l->qa0.prev = &l->qa0;
            l->q5c.next = l->q5c.prev = &l->q5c;
            d->next = d->prev = 0;
            l->tbl = &bt_glob.lnkTbl[j];
            if (l->tbl == 0)
                return 0;
            return l;
        }
        j = i + 1;
        if (j > 6)
            return 0;
        i = j;
    }
}
