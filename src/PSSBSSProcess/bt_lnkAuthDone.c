/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

extern unsigned char bt_hciStatus __asm__("d_083d6d9d");

void FUN_081f321c(struct bt_lnk *l);
void bt_lnkNotify(struct bt_lnk *l) __asm__("FUN_081ee174");
void bt_hciNotifyRegs(unsigned short mask) __asm__("FUN_081ec180");

void bt_lnkAuthDone(struct bt_lnk *l) __asm__("FUN_081f34b0");

void bt_lnkAuthDone(struct bt_lnk *l)
{
    unsigned char old = 0;
    struct bt_reg *r;

    if (bt_hciStatus == 0)
        l->f79 = 8;
    else {
        old = l->f79;
        l->f79 = 0;
    }
    l->f78 |= 1;
    FUN_081f321c(l);
    r = bt_glob.f170;
    if (r && (unsigned char)(old - 4) <= 1) {
        unsigned char st = bt_glob.f31;

        bt_glob.req = l;
        bt_glob.f31 = 0xf2;
        bt_glob.f30 = 43;
        bt_glob.f34 = r;
        r->cb(&bt_glob.f30);
        bt_glob.f31 = st;
    }
    l->busy = 0;
    bt_glob.f30 = 45;
    bt_glob.req = l;
    if (l->authReg)
        ((struct bt_reg *)l->authReg)->cb(&bt_glob.f30);
    if (bt_glob.f31 == 0) {
        bt_glob.f30 = 11;
        bt_lnkNotify(l);
        bt_hciNotifyRegs(0x400);
    }
}
