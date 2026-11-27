/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

void bt_hciScoChanged(int len, unsigned char *p) __asm__("FUN_081f15dc");

void bt_hciScoChanged(int len, unsigned char *p)
{
    struct bt_sco *s = &bt_glob.sco1;
    int fail = 0;
    struct bt_lnk *l;

    if (s->st == 3 && s->handle == le16_get(p + 1))
        s->busy = fail;
    else
        fail = 1;
    if (fail)
        return;
    bt_glob.f31 = p[0];
    s->handle = le16_get(p + 1);
    l = s->lnk;
    if (l->reg == 0)
        return;
    bt_glob.scoLnk = l;
    s->txIntv = p[3];
    s->retransWin = p[4];
    s->rxLen = le16_get(p + 5);
    s->txLen = le16_get(p + 7);
    bt_glob.scoP = s;
    bt_glob.scoHandle = s->handle;
    bt_glob.scoParmP = &s->parm;
    bt_glob.scoF44 = 2;
    bt_glob.scoParm = &s->txIntv;
    bt_glob.f30 = 28;
    bt_glob.f34 = l->reg;
    ((struct bt_reg *)l->reg)->cb(&bt_glob.f30);
}
