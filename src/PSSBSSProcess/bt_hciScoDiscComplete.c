/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

void bt_scoFailReqs(struct bt_sco *s) __asm__("FUN_081f1fac");
void bt_hciNotifyRegs(unsigned short mask) __asm__("FUN_081ec180");

int bt_hciScoDiscComplete(unsigned char ev, unsigned char *p) __asm__("FUN_081f20bc");

int bt_hciScoDiscComplete(unsigned char ev, unsigned char *p)
{
    struct bt_sco *s = &bt_glob.sco1;
    int fail = 0;
    struct bt_lnk *l;

    if ((unsigned char)(s->st - 3) <= 1 && s->handle == le16_get(p + 1))
        ;
    else
        fail = 1;
    if (fail)
        return 0;
    s->st = 4;
    bt_scoFailReqs(s);
    bt_glob.f31 = p[3];
    bt_glob.scoLnk = s->lnk;
    bt_glob.scoHandle = s->handle;
    bt_glob.scoP = s;
    bt_glob.f30 = 15;
    bt_glob.scoF44 = s->custom;
    bt_hciNotifyRegs(0x4000);
    s->st = fail;
    s->handle = 0x852;
    l = s->lnk;
    if (l->reg) {
        bt_glob.f34 = l->reg;
        ((struct bt_reg *)l->reg)->cb(&bt_glob.f30);
    }
    return 1;
}
