/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_pktTypeReq {
    struct dl dl;
    unsigned char busy;
    char pad9[13];
    unsigned short handle;
    char pad18[14];
    unsigned short pktType;
};

void bt_hciCmdComplete(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ebfb0");
void le16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea08a");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");

void bt_hciPktTypeStep(unsigned char step) __asm__("FUN_081f1540");

void bt_hciPktTypeStep(unsigned char step)
{
    struct bt_pktTypeReq *r = bt_glob.cur;

    switch (step) {
    case 1:
        bt_glob.tmrCb = (void *)bt_hciCmdComplete;
        bt_glob.tmrEv = 15;
        le16_put(&bt_glob.f63, r->handle);
        le16_put(&bt_glob.f65, r->pktType);
        bt_hciSend(0x40f, 4);
        return;
    case 3:
    case 4:
        ((struct bt_pktTypeReq *)bt_glob.cur)->busy = 0;
        break;
    }
    bt_hciClear();
}
