/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

int bt_hciScoDiscComplete(unsigned char ev, unsigned char *p) __asm__("FUN_081f20bc");
void bt_hciNotifyRegs(unsigned short mask) __asm__("FUN_081ec180");
void bt_scanQueue(int which) __asm__("FUN_081eda2c");
void bt_hciKick(void) __asm__("FUN_081ebc34");
int bt_lnkReqDrop(struct bt_lnk *l, unsigned char op, struct bt_hciCmd *c) __asm__("FUN_081eed44");
void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_lnkAuthDone(struct bt_lnk *l) __asm__("FUN_081f34b0");
void bt_lnkNotify42(struct bt_lnk *l) __asm__("FUN_081f28f8");
void bt_lnkEncDone(struct bt_lnk *l, unsigned char on) __asm__("FUN_081f32d8");
void bt_lnkSecRun(struct bt_lnk *l) __asm__("FUN_081f321c");
void bt_scoLnkDown(struct bt_lnk *l) __asm__("FUN_081f2254");
void bt_lnkFlush(struct bt_lnk *l) __asm__("FUN_08228428");
void bt_lnkFlushRegs(struct bt_lnk *l) __asm__("FUN_081eebd4");
void bt_lnkFree(struct bt_lnk *l) __asm__("FUN_081ee104") __attribute__((nothrow));

void bt_hciDisconnComplete(unsigned char ev, unsigned char *p) __asm__("FUN_081ef0c0");

static inline void bt_lnkDropReqs(struct bt_lnk *l)
{
    struct bt_hciCmd *cur;
    struct dl *q;
    struct dl *n;

    cur = 0;
    if (bt_glob.cur != 0 && ((struct bt_hciCmd *)bt_glob.cur)->op != 8
        && bt_lnkReqDrop(l, ((struct bt_hciCmd *)bt_glob.cur)->op, bt_glob.cur) == 1) {
        cur = bt_glob.cur;
        if (dl_contains(&bt_glob.hq[3], &cur->dl))
            dl_unlink(&cur->dl);
        bt_hciClear();
    }
    for (q = (&bt_glob.hq[1])->next, n = q->next; q != &bt_glob.hq[1]; q = n, n = n->next)
        if (bt_lnkReqDrop(l, ((struct bt_hciCmd *)q)->op, (struct bt_hciCmd *)q) == 1)
            dl_unlink(q);
    for (q = (&bt_glob.hq[3])->next, n = q->next; q != &bt_glob.hq[3]; q = n, n = n->next)
        if (bt_lnkReqDrop(l, ((struct bt_hciCmd *)q)->op, (struct bt_hciCmd *)q) == 1)
            dl_unlink(q);
    for (q = (&bt_glob.hq[4])->next, n = q->next; q != &bt_glob.hq[4]; q = n, n = n->next)
        if (q != &cur->dl && bt_lnkReqDrop(l, ((struct bt_hciCmd *)q)->op, (struct bt_hciCmd *)q) == 1)
            dl_unlink(q);
    if ((unsigned char)(l->f79 - 1) <= 6) {
        bt_glob.f31 = 2;
        bt_lnkAuthDone(l);
    }
    if (l->f7a == 1) {
        bt_glob.f31 = 2;
        bt_lnkNotify42(l);
    }
    if ((l->f7b == 3) | (l->f7b == 1)) {
        bt_glob.f31 = 2;
        bt_lnkEncDone(l, 0);
    }
}

void bt_hciDisconnComplete(unsigned char ev, unsigned char *p)
{
    struct bt_lnk *l;
    unsigned int i;

    if (bt_hciScoDiscComplete(ev, p) == 1)
        return;
    for (i = 0; i <= 6; i++) {
        l = &bt_glob.lnk[i];
        if (l->used > 2 && l->handle == le16_get(p + 1))
            break;
    }
    if (i > 6)
        return;
    if (p[0] != 0 && p[0] != 2) {
        if (l->busy == 0) {
            l->busy = 8;
            dl_insertTail(&bt_glob.hq[1], &l->dl);
            return;
        }
        l->used = 3;
        bt_glob.f30 = 6;
        bt_glob.f31 = p[3];
        bt_glob.reqSt = p[0];
        bt_glob.req = l;
        bt_hciNotifyRegs(32);
        return;
    }
    l->used = 4;
    bt_glob.f2018[1]--;
    if (bt_glob.hciState == 1 && bt_glob.f2018[1] == 0 && bt_glob.f241c != 2) {
        bt_scanQueue(0);
        bt_hciKick();
    }
    bt_glob.f31 = p[3];
    bt_lnkDropReqs(l);
    l->f7a = 0;
    l->f79 = 0;
    bt_lnkSecRun(l);
    l->busy = 0;
    if (l == bt_glob.cur)
        bt_hciClear();
    bt_scoLnkDown(l);
    bt_lnkFlush(l);
    if (bt_glob.f2018[1] == 0)
        bt_lnkFlush(&bt_glob.bcLnk);
    bt_glob.f31 = p[3];
    bt_glob.f30 = 6;
    bt_glob.reqSt = p[0];
    bt_glob.req = l;
    bt_lnkFlushRegs(l);
    bt_hciNotifyRegs(32);
    bt_lnkFree(l);
}
