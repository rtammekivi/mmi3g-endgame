/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dlist.h"

struct bt_hciBuf {
    struct dl dl;
    char pad8[40];
};

struct bt_hciPool {
    struct dl free;
    struct bt_hciBuf buf[20];
};

extern struct dl bt_hciQ[6] __asm__("d_083d6d6c");
extern struct dl bt_hciEvQ __asm__("d_083d6f00");
struct bt_hciRx {
    struct dl rx;
    struct bt_hciPool pool;
};
extern struct bt_hciRx bt_hciRxBlk __asm__("d_083d899c");
extern unsigned char bt_hciA __asm__("d_083d8dc8");
extern unsigned char bt_hciB __asm__("d_083d8de4");
extern unsigned char bt_hciC __asm__("d_083d8e00");
extern unsigned char bt_hciD __asm__("d_083d8d78");
extern unsigned char bt_hciE __asm__("d_083d6ee4");
extern unsigned char bt_hciF __asm__("d_083d8e9c");
extern unsigned short bt_hciG __asm__("d_083d6f2c");

int bt_hciOsInit(void) __asm__("FUN_082294a8");
int bt_l2Init(void) __asm__("FUN_081f7ea8");
int bt_sdpInit(void) __asm__("FUN_081f6c10");

int bt_timerHwInit(void) __asm__("FUN_081ebb14");

int bt_timerHwInit(void)
{
    unsigned int i;
    struct dl *p;
    struct dl *q;
    struct dl *r;
    struct dl *s;

    q = bt_hciQ;
    q->prev = q;
    q->next = q;
    p = q;
    p++;
    p->prev = p;
    q[1].next = p;
    p++;
    p->prev = p;
    q[2].next = p;
    p++;
    p->prev = p;
    q[3].next = p;
    p++;
    p->prev = p;
    q[4].next = p;
    p++;
    p->prev = p;
    q[5].next = p;
    bt_hciEvQ.prev = &bt_hciEvQ;
    bt_hciEvQ.next = &bt_hciEvQ;
    r = &bt_hciRxBlk.rx;
    r->prev = r;
    r->next = r;
    s = r + 1;
    s->prev = s;
    r[1].next = s;
    for (i = 0; i < 20; i++)
        dl_insertTail(&bt_hciRxBlk.pool.free, &bt_hciRxBlk.pool.buf[i].dl);
    bt_hciA = 15;
    bt_hciB = 15;
    bt_hciC = 15;
    bt_hciD = 31;
    bt_hciE = 2;
    bt_hciF = 0xff;
    bt_hciG = 96;
    if (bt_hciOsInit() != 0)
        return 1;
    if (bt_l2Init() == 1 || bt_sdpInit() == 1)
        return 1;
    return 0;
}
