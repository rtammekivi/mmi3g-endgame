/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

extern unsigned char bt_hciStatus __asm__("d_083d6d9d");

void FUN_081f321c(struct bt_lnk *l);
void bt_lnkNotify(struct bt_lnk *l) __asm__("FUN_081ee174");
void bt_hciNotifyRegs(unsigned short mask) __asm__("FUN_081ec180");

void bt_lnkEncDone(struct bt_lnk *l, unsigned char on) __asm__("FUN_081f32d8");

void bt_lnkEncDone(struct bt_lnk *l, unsigned char on)
{
    if (bt_hciStatus == 0) {
        if (on == 0)
            l->f7b = on;
        else
            l->f7b = 2;
    } else {
        if (l->f7b == 1)
            l->f7b = 0;
        else
            l->f7b = 2;
    }
    l->f78 |= 4;
    FUN_081f321c(l);
    if (l->busy == 13 && l->dl.next == 0)
        l->busy = 0;
    if (l->encReg) {
        bt_glob.req = l;
        bt_glob.f30 = 46;
        ((struct bt_reg *)l->encReg)->cb(&bt_glob.f30);
    }
    if (bt_glob.f31 == 0) {
        bt_glob.f30 = 12;
        bt_glob.req = l;
        bt_glob.reqSt = on;
        bt_lnkNotify(l);
        bt_hciNotifyRegs(0x800);
    }
}
