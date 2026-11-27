/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciCmdStatus(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ec048");
void le16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea08a");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_scoNotify(struct bt_sco *s, unsigned char ev) __asm__("FUN_081f1a00");

void bt_hciScoAddStep(unsigned char step) __asm__("FUN_081f1dc0");

void bt_hciScoAddStep(unsigned char step)
{
    if (step == 1) {
        struct bt_sco *s = bt_glob.cur;
        struct bt_lnk *l = s->lnk;

        bt_glob.tmrCb = (void *)bt_hciCmdStatus;
        bt_glob.tmrEv = 15;
        le16_put(&bt_glob.f63, l->handle);
        bt_glob.f65 = s->f26;
        (&bt_glob.f65)[1] = s->f26 >> 8;
        bt_hciSend(0x407, 4);
        return;
    }
    if (step == 3) {
        struct bt_sco *c = bt_glob.cur;

        if (bt_glob.f31)
            bt_scoNotify(c, 16);
        else if (c->st == 1)
            c->st = 6;
    }
    bt_hciClear();
}
