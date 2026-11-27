/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciReg {
    struct dl dl;
    void (*cb)(void *ev);
};

void bt_lnkNotify(struct bt_lnk *l) __asm__("FUN_081ee174");
void bt_lnkFlushRegs(struct bt_lnk *l) __asm__("FUN_081eebd4");
void bt_hciNotifyRegs(unsigned short mask) __asm__("FUN_081ec180");
void bt_lnkFree(struct bt_lnk *l) __asm__("FUN_081ee104");

void bt_lnkConnDone(struct bt_lnk *l, unsigned char ev) __asm__("FUN_081eec28");

void bt_lnkConnDone(struct bt_lnk *l, unsigned char ev)
{
    unsigned char busy = l->busy;
    unsigned short mask = 64;

    l->busy = 0;
    if (bt_glob.f174) {
        if (busy == 6 || busy == 7) {
            bt_glob.req = l;
            bt_glob.f34 = bt_glob.f174;
            if (busy == 6)
                bt_glob.f30 = 21;
            else
                bt_glob.f30 = 22;
            ((struct bt_hciReg *)bt_glob.f174)->cb(&bt_glob.f30);
        }
    }
    if (busy == 7)
        bt_glob.f31 = 22;
    bt_glob.f30 = 7;
    bt_glob.req = l;
    if (bt_glob.f31 == 0) {
        l->f88 = 1;
        l->used = 3;
        if (bt_glob.f20d8 == 2)
            l->f79 = 8;
        bt_glob.f2018[1]++;
        bt_lnkNotify(l);
    } else {
        l->used = 4;
        bt_lnkFlushRegs(l);
    }
    bt_glob.f30 = ev;
    if (ev == 4)
        mask = 8;
    bt_hciNotifyRegs(mask);
    if (bt_glob.f31)
        bt_lnkFree(l);
}
