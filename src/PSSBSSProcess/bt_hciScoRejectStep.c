/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciCmdStatus(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ec048");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int bt_featTest(unsigned char bit) __asm__("FUN_081f1080");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_scoNotify(struct bt_sco *s, unsigned char ev) __asm__("FUN_081f1a00");

void bt_hciScoRejectStep(unsigned char step) __asm__("FUN_081f1a98");

void bt_hciScoRejectStep(unsigned char step)
{
    struct bt_sco *s;
    unsigned short op;

    switch (step) {
    case 1: {
        struct bt_lnk *l;

        s = bt_glob.cur;
        l = s->lnk;
        bt_glob.tmrCb = (void *)bt_hciCmdStatus;
        bt_glob.tmrEv = 15;
        bt_memcpy(&bt_glob.f63, l->addr, 6);
        bt_glob.f69 = s->f28;
        if (bt_glob.lmpVer > 1 && bt_featTest(31))
            op = 0x42a;
        else
            op = 0x40a;
        bt_hciSend(op, 7);
        return;
    }
    case 3: {
        struct bt_sco *c = bt_glob.cur;

        c->busy = 0;
        if (bt_glob.f31)
            bt_scoNotify(c, 5);
        break;
    }
    }
    bt_hciClear();
}
