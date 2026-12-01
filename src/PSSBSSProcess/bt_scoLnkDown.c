/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_aclFlushHandle(unsigned short h) __asm__("FUN_081eba18");
void bt_hciNotifyRegs(unsigned short mask) __asm__("FUN_081ec180");
void bt_scoNotify(struct bt_sco *s, unsigned char ev) __asm__("FUN_081f1a00");
void bt_scoFailReqs(struct bt_sco *s) __asm__("FUN_081f1fac");

extern unsigned char bt_hciStatus __asm__("d_083d6d9d");

void bt_scoLnkDown(struct bt_lnk *l) __asm__("FUN_081f2254");

void bt_scoLnkDown(struct bt_lnk *l)
{
    struct bt_sco *s;
    unsigned z;

    bt_glob.f30 = 15;
    s = &bt_glob.sco1;
    if (l == s->lnk) {
        switch (s->st) {
        case 3:
            s->st = 4;
            bt_glob.scoLnk = l;
            bt_glob.scoHandle = s->handle;
            bt_glob.scoP = s;
            bt_glob.scoF44 = s->custom;
            bt_aclFlushHandle(*(volatile unsigned short *)&s->handle);
            s->handle = 0x852;
            s->st = 0;
            if (l->reg) {
                bt_glob.f34 = l->reg;
                ((struct bt_reg *)l->reg)->cb(&bt_glob.f30);
            }
            bt_hciNotifyRegs(0x4000);
            break;
        case 1:
            bt_hciStatus = 22;
            bt_scoNotify(s, 16);
        default:
            s->st = 4;
            bt_scoFailReqs(s);
            s->st = 0;
            break;
        }
        s->lnk = 0;
    }
    z = 0;
    l->reg = (void *)((unsigned)l < z);
}
