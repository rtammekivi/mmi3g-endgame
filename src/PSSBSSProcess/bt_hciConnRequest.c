/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

extern struct dl bt_connRej __asm__("d_083d8d70");
extern unsigned char bt_connRejAddr[6] __asm__("d_083d8d7c");
extern unsigned char bt_connRejBusy __asm__("d_083d8d82");

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
struct bt_lnk *bt_lnkAlloc(void) __asm__("FUN_081ee054");
int bt_scoConnRequest(unsigned char ev, unsigned char *p) __asm__("FUN_081f17a0");
void bt_hciLock(void) __asm__("FUN_081efbcc");
void dl_insertHead(struct dl *h, struct dl *n) __asm__("FUN_081ea130");
void bt_hciKick(void) __asm__("FUN_081ebc34");

void bt_hciConnRequest(unsigned char ev, unsigned char *p) __asm__("FUN_081ee1b4");

void bt_hciConnRequest(unsigned char ev, unsigned char *p)
{
    struct bt_lnk *l;

    bt_memcpy(bt_connRejAddr, p, 6);
    if ((p[9] == 0) | (p[9] == 2)) {
        if (bt_scoConnRequest(ev, p) == 1)
            return;
        goto reject;
    }
    l = bt_lnkAlloc();
    if (l == 0)
        goto reject;
    bt_memcpy(l->addr, p, 6);
    l->cod = p[6] | p[7] << 8 | p[8] << 16;
    l->used = 2;
    bt_glob.f2018[0]++;
    if (bt_glob.f174 != 0) {
        bt_glob.req = l;
        bt_glob.f30 = 20;
        bt_hciLock();
        ((struct bt_reg *)bt_glob.f174)->cb(&bt_glob.f30);
        return;
    }
    l->busy = 6;
    l->f73 = 0;
    if (bt_glob.f178 == 0)
        l->acceptRole = l->role = 0;
    else
        l->acceptRole = l->role = 1;
    dl_insertHead(&bt_glob.hq[1], &l->dl);
    bt_hciKick();
    return;
reject:
    {
        int v = 13;
        __asm__ ("" : "+r" (v));
        bt_connRejBusy = v;
    }
    dl_insertHead(&bt_glob.hq[1], &bt_connRej);
    bt_hciKick();
}
