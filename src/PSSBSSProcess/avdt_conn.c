/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
int bt_l2PsmRegister(struct avdt_psm *p) __asm__("FUN_08227918");
int avdt_reset(void) __asm__("FUN_08232178");
void avdt_hInit(void) __asm__("FUN_0821ce68");
void avdt_l2Event(void) __asm__("FUN_0821cfe4");
void avdt_connInit(struct avdt_conn *c) __asm__("FUN_0821d1b4");
int avdt_lnkConnect(struct avdt_lnk *l, void *a, int b) __asm__("FUN_0821d0e0");
int avdt_lnkAccept(struct avdt_lnk *l, int ok) __asm__("FUN_0821d124");
int avdt_lnkClose(struct avdt_lnk *l) __asm__("FUN_0821d0ac");

struct avdt_cap *avdt_capFind(struct avdt_sep *s, unsigned short id) __asm__("FUN_0821be64");
int avdt_init(void) __asm__("FUN_0821be9c");
int avdt_add(struct avdt_conn *c, void *cb) __asm__("FUN_0821bf54");
int avdt_remove(struct avdt_conn *c) __asm__("FUN_0821bfd8");
int avdt_connect(struct avdt_conn *c, void *a) __asm__("FUN_0821c034");
int avdt_accept(struct avdt_conn *c, int ok) __asm__("FUN_0821c098");
int avdt_close(struct avdt_conn *c) __asm__("FUN_0821c0f8");

static __inline__ void dl_init(struct dl *l)
{
    l->next = l->prev = l;
}

struct avdt_cap *avdt_capFind(struct avdt_sep *s, unsigned short id)
{
    struct dl *n;

    for (n = s->caps.next; n != &s->caps; n = n->next)
        if (((struct avdt_cap *)n)->id == id)
            break;
    if (n == &s->caps)
        n = 0;
    return (struct avdt_cap *)n;
}

int avdt_init(void)
{
    int ret = avdt_reset();
    unsigned i;

    if (ret != 0) {
        avdt_hInit();
        avdt.psm.cb = avdt_l2Event;
        avdt.psm.psm = 25;
        avdt.psm.mtu = 0x2a0;
        avdt.psm.f8 = 48;
        if (bt_l2PsmRegister(&avdt.psm) != 0)
            ret = 0;
        dl_init(&avdt.conns);
        dl_init(&avdt.seps);
        dl_init(&avdt_free);
        for (i = 0; i < 4; i++) {
            avdt.bufs[i].p = avdt_mem[i];
            dl_insertTail(&avdt_free, &avdt.bufs[i].link);
        }
    }
    return ret;
}

int avdt_add(struct avdt_conn *c, void *cb)
{
    int ret = 0;

    if (c == 0)
        return 18;
    if (cb == 0)
        return 18;
    if (dl_contains(&avdt.conns, &c->link) == 0) {
        bt_memset(c, 0, sizeof(*c));
        c->cb = cb;
        avdt_connInit(c);
        dl_insertTail(&avdt.conns, &c->link);
        c->q.next = c->q.prev = &c->q;
    } else {
        ret = 5;
    }
    return ret;
}

int avdt_remove(struct avdt_conn *c)
{
    int ret = 0;

    if (c == 0)
        return 18;
    if (dl_contains(&avdt.conns, &c->link) != 0) {
        if (avdt_lnkBusy(&c->lnk) == 0)
            dl_unlink(&c->link);
        else
            ret = 11;
    } else {
        ret = 13;
    }
    return ret;
}

int avdt_connect(struct avdt_conn *c, void *a)
{
    int ret = 13;

    if (c == 0)
        return 18;
    if (a == 0)
        return 18;
    if (dl_contains(&avdt.conns, &c->link) != 0) {
        ret = 11;
        if (avdt_lnkBusy(&c->lnk) == 0)
            ret = avdt_lnkConnect(&c->lnk, a, 1);
    }
    return ret;
}

int avdt_accept(struct avdt_conn *c, int ok)
{
    int ret = 13;

    if (c == 0)
        return 18;
    if (dl_contains(&avdt.conns, &c->link) != 0) {
        ret = 11;
        if (avdt_lnkBusy(&c->lnk) == 0)
            ret = avdt_lnkAccept(&c->lnk, ok);
    }
    return ret;
}

int avdt_close(struct avdt_conn *c)
{
    int ret = 13;

    if (c == 0)
        return 18;
    if (dl_contains(&avdt.conns, &c->link) != 0) {
        ret = 17;
        if (avdt_lnkBusy(&c->lnk) != 0)
            ret = avdt_lnkClose(&c->lnk);
    }
    return ret;
}
