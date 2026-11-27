/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void avdt_lnkInit(struct avdt_lnk *l, void (*cb)(struct avdt_lnk *l, struct avdt_lev *e)) __asm__("FUN_0821d090");
void avdt_sepEvent(struct avdt_lnk *l, struct avdt_lev *e) __asm__("FUN_0821f34c");

int avdt_sepAdd(struct avdt_sep *s, void *cb) __asm__("FUN_0821c150");

static inline struct dl *dl_first(struct dl *h)
{
    return h->next;
}

int avdt_sepAdd(struct avdt_sep *s, void *cb)
{
    int ret = 0;
    struct avdt_conn *c;
    struct avdt_sep *e;

    if (s == 0)
        return 18;
    if (cb == 0)
        return 18;
    if ((s->f8 & 0xf0) != 0)
        return 18;
    if ((s->f9 & 0xfe) != 0)
        return 18;
    if (dl_contains(&avdt.seps, &s->link) == 0) {
        if (avdt.nseps <= 62) {
            s->used = 0;
            s->conn = 0;
            bt_memset(&s->d1, 0, sizeof(s->d1));
            bt_memset(&s->d2, 0, sizeof(s->d2));
            s->d1.p = s->b1;
            s->d2.p = s->b2;
            bt_memset(&s->d4, 0, sizeof(s->d4));
            bt_memset(&s->d3, 0, sizeof(s->d3));
            s->codec = cb;
            s->d4.p = s->b4;
            s->f80 = 0;
            ((struct avdt_d8 *)(void *)&s->d3)->p = s->b3;
            s->caps.next = s->caps.prev = &s->caps;
            avdt_lnkInit(&s->lnk, avdt_sepEvent);
            s->seid = 1;
            for (c = (struct avdt_conn *)dl_first(&avdt.conns); &c->link != &avdt.conns;
                 c = (struct avdt_conn *)c->link.next)
                for (e = (struct avdt_sep *)c->q.next; &e->link != &c->q; e = (struct avdt_sep *)e->link.next)
                    if (e->seid == s->seid)
                        s->seid++;
            for (e = (struct avdt_sep *)avdt.seps.next; &e->link != &avdt.seps; e = (struct avdt_sep *)e->link.next)
                if (e->seid == s->seid)
                    s->seid++;
            dl_insertTail(&avdt.seps, &s->link);
            avdt.nseps++;
        } else
            ret = 12;
    } else
        ret = 5;
    return ret;
}
