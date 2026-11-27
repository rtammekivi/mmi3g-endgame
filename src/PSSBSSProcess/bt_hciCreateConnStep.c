/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciCmdStatus(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ec048");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void le16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea08a");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_lnkConnDone(struct bt_lnk *l, unsigned char ev) __asm__("FUN_081eec28");
void bt_hciClear(void) __asm__("FUN_081ebf88");

void bt_hciCreateConnStep(unsigned char step) __asm__("FUN_081eefe4");

void bt_hciCreateConnStep(unsigned char step)
{
    switch (step) {
    case 1:
        bt_glob.tmrCb = (void *)bt_hciCmdStatus;
        bt_glob.tmrEv = 15;
        bt_memcpy(&bt_glob.f63, ((struct bt_lnk *)bt_glob.cur)->addr, 6);
        le16_put(&bt_glob.f63 + 6, ((struct bt_lnk *)bt_glob.cur)->pktType);
        (&bt_glob.f63)[8] = ((struct bt_lnk *)bt_glob.cur)->psr;
        (&bt_glob.f63)[9] = ((struct bt_lnk *)bt_glob.cur)->psm;
        le16_put(&bt_glob.f63 + 10, ((struct bt_lnk *)bt_glob.cur)->clkoff);
        (&bt_glob.f63)[12] = ((struct bt_lnk *)bt_glob.cur)->roleSw;
        bt_hciSend(0x405, 13);
        return;
    case 3:
        if (bt_glob.f31)
            bt_lnkConnDone(bt_glob.cur, 7);
        break;
    }
    bt_hciClear();
}
