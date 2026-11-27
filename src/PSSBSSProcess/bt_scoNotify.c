/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciNotifyRegs(unsigned short mask) __asm__("FUN_081ec180");

void bt_scoNotify(struct bt_sco *s, unsigned char ev) __asm__("FUN_081f1a00");

void bt_scoNotify(struct bt_sco *s, unsigned char ev)
{
    unsigned char b = s->busy;
    struct bt_lnk *l;

    s->busy = 0;
    if (b == 29)
        bt_glob.f31 = 22;
    if (bt_glob.f31)
        s->st = 0;
    else
        s->st = 3;
    l = s->lnk;
    bt_glob.scoLnk = l;
    bt_glob.scoHandle = s->handle;
    bt_glob.scoP = s;
    bt_glob.scoF44 = s->custom;
    bt_glob.f30 = ev;
    if (l->reg) {
        bt_glob.f34 = l->reg;
        ((struct bt_reg *)l->reg)->cb(&bt_glob.f30);
    }
    bt_hciNotifyRegs(ev == 5 ? 16 : 0x8000);
}
