/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_l2PsmRegister(struct bt_l2Psm *p) __asm__("FUN_08227918");
void bt_chL2Event(void) __asm__("FUN_081f6558");
void bt_chEvent0(void *c, unsigned char ctl) __asm__("FUN_081f5a34");
void bt_chOpenEvent(void *c, unsigned char ctl) __asm__("FUN_081f5d40");
void bt_chEvent2(void *c, unsigned char ctl) __asm__("FUN_081f6870");
void bt_chMscEvent(void *c, unsigned char ctl) __asm__("FUN_081f5bf8");
void bt_chDiscingEvent(void *c, unsigned char ctl) __asm__("FUN_081f6774");
void bt_chMuxEvent(void *c, unsigned char ctl) __asm__("FUN_081f55e0");
void bt_chConnectingEvent(void *c, unsigned char ctl) __asm__("FUN_081f6014");
void bt_chEvent7(void *c, unsigned char ctl) __asm__("FUN_081f5b60");

int bt_chInit(void) __asm__("FUN_081f6c10");

int bt_chInit(void)
{
    unsigned int i;

    bt_glob.chPsm.cb = bt_chL2Event;
    bt_glob.chPsm.f4 = 3;
    bt_glob.chPsm.mtu = 0x2a0;
    bt_glob.chPsm.f8 = 28;
    if (bt_l2PsmRegister(&bt_glob.chPsm) != 0)
        return 1;
    for (i = 0; i < 8; i++) {
        bt_srvChans[i].list.prev = &bt_srvChans[i].list;
        bt_srvChans[i].list.next = &bt_srvChans[i].list;
    }
    bt_glob.chHandler[0] = bt_chEvent0;
    bt_glob.chHandler[1] = bt_chOpenEvent;
    bt_glob.chHandler[2] = bt_chEvent2;
    bt_glob.chHandler[3] = bt_chMscEvent;
    bt_glob.chHandler[4] = bt_chDiscingEvent;
    bt_glob.chHandler[5] = bt_chMuxEvent;
    bt_glob.chHandler[6] = bt_chConnectingEvent;
    bt_glob.chHandler[7] = bt_chEvent7;
    return 0;
}
