/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_secReg {
    struct dl dl;
    int f8;
    int fc;
    unsigned char flags;
};

int bt_secRegister(struct bt_secReg *s) __asm__("FUN_081f0a08");

int bt_secRegister(struct bt_secReg *s)
{
    struct bt_secReg *e;
    struct dl *h;
    int ret = 18;

    if (s == 0)
        goto out;
    h = &bt_glob.hq[2];
    if (dl_contains(h, &s->dl)) {
        ret = 1;
        goto out;
    }
    if ((s->flags & 6) && ((s->flags & 1) ^ 1))
        goto out;
    if ((s->flags & 0x30) && !(s->flags & 8))
        goto out;
    if (bt_glob.hciState > 1) {
        ret = 22;
        goto out;
    }
    for (e = (struct bt_secReg *)h->next; e != (struct bt_secReg *)&bt_glob.hq[2];
         e = (struct bt_secReg *)e->dl.next)
        if (e->f8 == s->f8 && e->fc == s->fc) {
            ret = 5;
            goto out;
        }
    dl_insertTail(&bt_glob.hq[2], &s->dl);
    ret = 0;
out:
    return ret;
}
