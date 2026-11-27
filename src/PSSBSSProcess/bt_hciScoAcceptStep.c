/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciCmdStatus(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ec048");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int bt_featTest(unsigned char bit) __asm__("FUN_081f1080");
void le32_put(unsigned char *p, unsigned int v) __asm__("FUN_081ea0a6");
void le16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea08a");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_scoNotify(struct bt_sco *s, unsigned char ev) __asm__("FUN_081f1a00");

void bt_hciScoAcceptStep(unsigned char step) __asm__("FUN_081f1b5c");

void bt_hciScoAcceptStep(unsigned char step)
{
    switch (step) {
    case 1: {
        struct bt_sco *s = bt_glob.cur;
        struct bt_lnk *l = s->lnk;
        unsigned short op;
        unsigned char len;

        bt_glob.tmrCb = (void *)bt_hciCmdStatus;
        bt_glob.tmrEv = 15;
        bt_memcpy(&bt_glob.f63, l->addr, 6);
        if (bt_glob.lmpVer > 1 && bt_featTest(31)) {
            if (s->custom == 0) {
                s->parm.txBw = 8000;
                s->parm.rxBw = 8000;
                s->parm.maxLat = 7;
                s->parm.voice = bt_glob.scoVoice;
                s->parm.retrans = 0;
                s->parm.pktType = 0;
                if (bt_featTest(11))
                    s->parm.pktType |= 1;
                if (bt_featTest(12))
                    s->parm.pktType |= 2;
                if (bt_featTest(13))
                    s->parm.pktType |= 4;
            }
            le32_put(&bt_glob.f69, s->parm.txBw);
            le32_put(&bt_glob.f69 + 4, s->parm.rxBw);
            le16_put(&bt_glob.f69 + 8, s->parm.maxLat);
            le16_put(&bt_glob.f69 + 10, s->parm.voice);
            (&bt_glob.f69)[12] = s->parm.retrans;
            le16_put(&bt_glob.f69 + 13, s->parm.pktType);
            op = 0x429;
            len = 21;
        } else {
            bt_glob.f69 = 0;
            op = 0x409;
            len = 7;
        }
        bt_hciSend(op, len);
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
