/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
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

void avdt_hInit(void)
{
    avdt.h[0] = avdt_lnkIdle;
    avdt.h[1] = avdt_lnkConnecting;
    avdt.h[2] = avdt_lnkAccepting;
    avdt.h[3] = avdt_lnkConfig;
    avdt.h[4] = avdt_lnkConfig2;
    avdt.h[5] = avdt_lnkOpen;
}

struct avdt_conn *avdt_connByAddr(void *addr)
{
    struct dl *n;

    for (n = avdt_conns.next; n != &avdt_conns; n = n->next)
        if (((struct avdt_conn *)n)->lnk.f8 != 0 && ((struct avdt_conn *)n)->lnk.f8 == addr)
            break;
    if (n == &avdt_conns)
        n = 0;
    return (struct avdt_conn *)n;
}

struct avdt_conn *avdt_connFree(void)
{
    struct dl *n;

    for (n = avdt_conns.next; n != &avdt_conns; n = n->next)
        if (((struct avdt_conn *)n)->lnk.state == 0)
            break;
    if (n == &avdt_conns)
        n = 0;
    return (struct avdt_conn *)n;
}

struct avdt_lnk *avdt_lnkFind(struct avdt_conn *c, unsigned short cid)
{
    struct avdt_lnk *l = &c->lnk;
    struct dl *n;

    if (l->cid != cid) {
        for (n = c->q.next; n != &c->q; n = n->next)
            if (((struct avdt_sep *)n)->lnk.cid == cid && ((struct avdt_sep *)n)->used > 1) {
                l = &((struct avdt_sep *)n)->lnk;
                break;
            }
        if (n == &c->q)
            l = 0;
    }
    return l;
}
