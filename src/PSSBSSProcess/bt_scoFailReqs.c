/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciReq {
    struct dl dl;
    unsigned char busy;
};

extern struct dl bt_hq1 __asm__("d_083d6d74");
extern struct dl bt_hq3 __asm__("d_083d6d84");
extern struct dl bt_hq4 __asm__("d_083d6d8c");

int dl_contains(struct dl *h, struct dl *n) __asm__("FUN_081ea17e");
void dl_unlink(struct dl *n) __asm__("FUN_081ea160");
void bt_hciClear(void) __asm__("FUN_081ebf88");
int bt_scoReqFail(struct bt_sco *s, struct bt_hciReq *r) __asm__("FUN_081f1f3c");

void bt_scoFailReqs(struct bt_sco *s) __asm__("FUN_081f1fac");

void bt_scoFailReqs(struct bt_sco *s)
{
    struct dl *e;
    struct dl *n;
    struct dl *cur = 0;

    if (bt_glob.cur && ((struct bt_hciReq *)bt_glob.cur)->busy == 26 && bt_scoReqFail(s, bt_glob.cur) == 1) {
        cur = bt_glob.cur;
        if (dl_contains(&bt_glob.hq[3], cur))
            dl_unlink(cur);
        bt_hciClear();
    }
    for (e = bt_hq1.next, n = e->next; e != &bt_hq1; e = n, n = e->next)
        if (((struct bt_hciReq *)e)->busy == 26 && bt_scoReqFail(s, (struct bt_hciReq *)e) == 1)
            dl_unlink(e);
    for (e = bt_hq3.next, n = e->next; e != &bt_hq3; e = n, n = e->next)
        if (e != cur && ((struct bt_hciReq *)e)->busy == 26 && bt_scoReqFail(s, (struct bt_hciReq *)e) == 1)
            dl_unlink(e);
    for (e = bt_hq4.next, n = e->next; e != &bt_hq4; e = n, n = e->next)
        if (e != cur && ((struct bt_hciReq *)e)->busy == 26 && bt_scoReqFail(s, (struct bt_hciReq *)e) == 1)
            dl_unlink(e);
}
