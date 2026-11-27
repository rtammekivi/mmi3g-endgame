/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciCmdStatus(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ec048");
void le16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea08a");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_lnkModeChanged(struct bt_lnk *l) __asm__("FUN_081ee444");

void bt_hciSniffStep(unsigned char step) __asm__("FUN_081ee6b0");

void bt_hciSniffStep(unsigned char step)
{
    switch (step) {
    case 1:
        bt_glob.tmrCb = (void *)bt_hciCmdStatus;
        bt_glob.tmrEv = 15;
        le16_put(&bt_glob.f63, ((struct bt_lnk *)bt_glob.cur)->handle);
        le16_put(&bt_glob.f63 + 2, ((struct bt_lnk *)bt_glob.cur)->maxIntv);
        le16_put(&bt_glob.f63 + 4, ((struct bt_lnk *)bt_glob.cur)->minIntv);
        le16_put(&bt_glob.f63 + 6, ((struct bt_lnk *)bt_glob.cur)->attempt);
        le16_put(&bt_glob.f63 + 8, ((struct bt_lnk *)bt_glob.cur)->timeout);
        bt_hciSend(0x803, 10);
        return;
    case 3:
        if (bt_glob.f31) {
            bt_glob.reqSt = ((struct bt_lnk *)bt_glob.cur)->mode;
            bt_lnkModeChanged(bt_glob.cur);
        }
        break;
    }
    bt_hciClear();
}
