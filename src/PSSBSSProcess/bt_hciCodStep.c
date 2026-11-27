/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

struct bt_hciTmr {
    char pad0[0x20];
    void (*cb)(unsigned char ev, int len, unsigned char *p);
};

struct bt_hciCod {
    unsigned char pending;
    char pad1[0x23];
    unsigned int service;
    unsigned int device;
    unsigned int cur;
};

extern struct bt_hciTmr bt_hciTmrA __asm__("d_083d6ea8");
extern unsigned char bt_hciTmrEv __asm__("d_083d6ecc");
extern struct bt_hciCod bt_hciCod __asm__("d_083d8e28");
extern unsigned char bt_hciCodBusy __asm__("d_083d8e1c");

void bt_hciCmdComplete(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ebfb0");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_hciCodChanged(void) __asm__("FUN_081ebe98");

void bt_hciCodStep(unsigned char step) __asm__("FUN_081ece9c");

void bt_hciCodStep(unsigned char step)
{
    switch (step) {
    case 1:
        bt_hciTmrA.cb = bt_hciCmdComplete;
        bt_hciTmrEv = 14;
        bt_hciCod.cur = bt_hciCod.service | bt_hciCod.device;
        le32_put(&bt_glob.f63, bt_hciCod.cur);
        bt_hciSend(0xc24, 3);
        return;
    case 3:
    case 4:
        bt_hciCodBusy = 0;
        if (bt_hciCod.cur != (bt_hciCod.service | bt_hciCod.device))
            bt_hciCodChanged();
        break;
    }
    bt_hciClear();
}
