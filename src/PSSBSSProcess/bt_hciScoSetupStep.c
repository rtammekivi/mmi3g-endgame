/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciCmdStatus(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ec048");
void le32_put(unsigned char *p, unsigned int v) __asm__("FUN_081ea0a6");
void le16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea08a");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_scoNotify(struct bt_sco *s, unsigned char ev) __asm__("FUN_081f1a00");

extern unsigned char bt_hciParm65[] __asm__("d_083d6dd1");

void bt_hciScoSetupStep(unsigned char step) __asm__("FUN_081f1ccc");

void bt_hciScoSetupStep(unsigned char step)
{
    if (step == 1) {
        struct bt_sco *s = bt_glob.cur;
        struct bt_lnk *l = s->lnk;

        bt_glob.tmrCb = (void *)bt_hciCmdStatus;
        bt_glob.tmrEv = 15;
        if (s->st != 3)
            le16_put(&bt_glob.f63, l->handle);
        else
            le16_put(&bt_glob.f63, s->handle);
        le32_put(bt_hciParm65, s->parm.txBw);
        le32_put(bt_hciParm65 + 4, s->parm.rxBw);
        le16_put(bt_hciParm65 + 8, s->parm.maxLat);
        le16_put(bt_hciParm65 + 10, s->parm.voice);
        bt_hciParm65[12] = s->parm.retrans;
        le16_put(bt_hciParm65 + 13, s->parm.pktType);
        bt_hciSend(0x428, 17);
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
