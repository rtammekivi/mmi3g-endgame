/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciCmdStatus(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ec048");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_lnkConnDone(struct bt_lnk *l, unsigned char ev) __asm__("FUN_081eec28");
void bt_hciClear(void) __asm__("FUN_081ebf88");

void bt_hciAcceptConnStep(unsigned char step) __asm__("FUN_081eef48");

void bt_hciAcceptConnStep(unsigned char step)
{
    switch (step) {
    case 1:
        bt_glob.tmrCb = (void *)bt_hciCmdStatus;
        bt_glob.tmrEv = 15;
        bt_memcpy(&bt_glob.f63, ((struct bt_lnk *)bt_glob.cur)->addr, 6);
        bt_glob.f69 = ((struct bt_lnk *)bt_glob.cur)->acceptRole;
        bt_hciSend(0x409, 7);
        return;
    case 3:
        if (bt_glob.f31)
            bt_lnkConnDone(bt_glob.cur, 4);
        break;
    }
    bt_hciClear();
}
