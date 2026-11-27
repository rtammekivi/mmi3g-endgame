/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciReq {
    struct dl dl;
    unsigned char busy;
};

void bt_hciReqFail(unsigned char op, struct bt_hciReq *r) __asm__("FUN_081ec904");
struct bt_hciReq *bt_hciReqAt(int i) __asm__("FUN_081ef41c");
void bt_hciScanOff(void) __asm__("FUN_081ec1d0");
void bt_hciInqDone(void) __asm__("FUN_081ec208");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");

void bt_hciReset(void) __asm__("FUN_081ecaa0");

void bt_hciReset(void)
{
    struct bt_hciReq *last = 0;
    struct bt_hciReq *p;
    int i;

    if (bt_glob.cur) {
        bt_hciReqFail(((struct bt_hciReq *)bt_glob.cur)->busy, bt_glob.cur);
        last = bt_glob.cur;
    }
    {
        struct dl *q = &bt_glob.hq[1];
        struct bt_hciReq *p;

        if (q->next != q)
            do {
                bt_glob.cur = dl_removeHead(&bt_glob.hq[1]);
                p = bt_glob.cur;
                p->dl.next = p->dl.prev = 0;
                bt_hciReqFail(p->busy, p);
            } while (bt_glob.hq[1].next != &bt_glob.hq[1]);
    }
    {
        struct dl *q = &bt_glob.hq[3];
        struct bt_hciReq *p;

        if (q->next != q)
            do {
                bt_glob.cur = p = (struct bt_hciReq *)dl_removeHead(&bt_glob.hq[3]);
                if (p != last) {
                    p->dl.next = p->dl.prev = 0;
                    bt_hciReqFail(p->busy, p);
                }
            } while (bt_glob.hq[3].next != &bt_glob.hq[3]);
    }
    {
        struct dl *q = &bt_glob.hq[4];
        struct bt_hciReq *p;

        if (q->next != q)
            do {
                bt_glob.cur = p = (struct bt_hciReq *)dl_removeHead(&bt_glob.hq[4]);
                if (p != last) {
                    p->dl.next = p->dl.prev = 0;
                    bt_hciReqFail(p->busy, p);
                }
            } while (bt_glob.hq[4].next != &bt_glob.hq[4]);
    }
    for (i = 0; (p = bt_hciReqAt(i)) != 0; i++)
        if (p->busy)
            if (p != last)
                bt_hciReqFail(p->busy, p);
    if (bt_glob.f50 & 1)
        bt_hciScanOff();
    if (bt_glob.f50 & 2)
        bt_hciInqDone();
    {
        struct dl *q = &bt_glob.f58;

        if (q->next) {
            bt_glob.f50 &= ~0x10;
            q->next = q->prev = 0;
        }
    }
    bt_glob.f50 = 0;
    bt_glob.cur = 0;
    bt_glob.f20d8 = 0;
    bt_glob.f20dc = 0;
    bt_glob.f2018[0] = 0;
    bt_glob.f2018[1] = 0;
    bt_glob.f2018[2] = 0;
    bt_glob.f17a = 0;
    bt_glob.f17b = 0;
    bt_glob.f201c = 0;
    bt_glob.key[0].valid = 0;
    bt_memset(bt_glob.key[0].data, 0, 8);
    bt_glob.key[1].valid = 0;
    bt_memset(bt_glob.key[1].data, 0, 8);
    bt_glob.key[2].valid = 0;
    bt_memset(bt_glob.key[2].data, 0, 8);
}
