/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt.h"

int bt_l2Connect(struct avdt_psm *p, int psm, void *addr, int a, struct avdt_lnk *l) __asm__("FUN_08227bec");
int bt_l2ConnectRsp(unsigned short cid, int res, int st) __asm__("FUN_08227d8c");
int bt_l2Disconnect(unsigned short cid) __asm__("FUN_08227f88");
void avdt_lnkIdle(struct avdt_lnk *l, struct avdt_l2ev *e) __asm__("FUN_0821cc84");
void avdt_lnkConnecting(struct avdt_lnk *l, struct avdt_l2ev *e) __asm__("FUN_0821ccc8");
void avdt_lnkAccepting(struct avdt_lnk *l, struct avdt_l2ev *e) __asm__("FUN_0821cd1c");
void avdt_lnkConfig(struct avdt_lnk *l, struct avdt_l2ev *e) __asm__("FUN_0821cd70");
void avdt_lnkConfig2(struct avdt_lnk *l, struct avdt_l2ev *e) __asm__("FUN_0821cdb8");
void avdt_lnkOpen(struct avdt_lnk *l, struct avdt_l2ev *e) __asm__("FUN_0821ce00");
void avdt_connEvent(struct avdt_lnk *l, struct avdt_lev *e) __asm__("FUN_0821f1f0");

void avdt_hInit(void) __asm__("FUN_0821ce68");
struct avdt_conn *avdt_connByAddr(void *addr) __asm__("FUN_0821ceac");
struct avdt_conn *avdt_connFree(void) __asm__("FUN_0821cee4");
struct avdt_lnk *avdt_lnkFind(struct avdt_conn *c, unsigned short cid) __asm__("FUN_0821cf1c");
struct avdt_lnk *avdt_lnkByAddr(void *addr, unsigned short cid) __asm__("FUN_0821cf80");
void avdt_l2Event(unsigned short cid, struct avdt_l2ev *e) __asm__("FUN_0821cfe4");
void avdt_lnkInit(struct avdt_lnk *l, void (*cb)(struct avdt_lnk *l, struct avdt_lev *e)) __asm__("FUN_0821d090");
int avdt_lnkClose(struct avdt_lnk *l) __asm__("FUN_0821d0ac");
int avdt_lnkConnect(struct avdt_lnk *l, void *addr, int b) __asm__("FUN_0821d0e0");
int avdt_lnkAccept(struct avdt_lnk *l, int ok) __asm__("FUN_0821d124");
void avdt_sepInsert(struct avdt_sep *s) __asm__("FUN_0821d174");
void avdt_connInit(struct avdt_conn *c) __asm__("FUN_0821d1b4");

struct avdt_lnk *avdt_lnkByAddr(void *addr, unsigned short cid)
{
    struct avdt_lnk *l = 0;
    struct dl *n;

    for (n = avdt_conns.next; n != &avdt_conns; n = n->next) {
        struct avdt_conn *c = (struct avdt_conn *)n;
        if (c->q.next != &c->q) {
            l = avdt_lnkFind(c, cid);
            if (l != 0 && l->f8 == addr)
                break;
        }
    }
    if (n == &avdt_conns)
        l = 0;
    return l;
}

void avdt_l2Event(unsigned short cid, struct avdt_l2ev *e)
{
    struct avdt_conn *c = avdt_connByAddr(e->f4);
    struct avdt_lnk *l;

    if (c != 0) {
        if (e->type != 1) {
            l = avdt_lnkFind(c, cid);
            if (l == 0)
                return;
        } else {
            l = avdt_lnkFind(c, 0);
            if (l == 0)
                goto reject;
            l->cid = cid;
        }
    } else if (e->type == 1) {
        c = avdt_connFree();
        if (c != 0) {
            l = &c->lnk;
            l->cid = cid;
        } else {
reject:
            bt_l2ConnectRsp(cid, 4, 0);
            return;
        }
    } else {
        l = avdt_lnkByAddr(e->f4, cid);
        if (l == 0)
            return;
    }
    avdt.h[l->state](l, e);
}

void avdt_lnkInit(struct avdt_lnk *l, void (*cb)(struct avdt_lnk *l, struct avdt_lev *e))
{
    l->f8 = 0;
    l->cb = cb;
    l->state = 0;
    l->cid = 0;
}

int avdt_lnkClose(struct avdt_lnk *l)
{
    int ret = 0;

    if (l->state != 0) {
        ret = bt_l2Disconnect(l->cid);
        if (ret == 2)
            l->state = 3;
    }
    return ret;
}

int avdt_lnkConnect(struct avdt_lnk *l, void *addr, int b)
{
    int ret = bt_l2Connect(&avdt.psm, 25, addr, 0, l);

    if (ret == 2) {
        l->state = 1;
        l->f8 = addr;
    }
    return ret;
}

int avdt_lnkAccept(struct avdt_lnk *l, int ok)
{
    int ret;

    if (ok)
        ret = bt_l2ConnectRsp(l->cid, 0, 0);
    else
        ret = bt_l2ConnectRsp(l->cid, 4, 0);

    if (ret == 2)
        l->state = ret;
    return ret;
}

int avdt_lnkBusy(struct avdt_lnk *l)
{
    if (l->state != 0)
        return 1;
    return 0;
}

void avdt_sepInsert(struct avdt_sep *s)
{
    struct dl *n;

    for (n = avdt.seps.next; n != &avdt.seps; n = n->next)
        if (s->seid <= ((struct avdt_sep *)n)->seid)
            break;
    dl_insertTail(n, &s->link);
}

void avdt_connInit(struct avdt_conn *c)
{
    avdt_lnkInit(&c->lnk, avdt_connEvent);
}
