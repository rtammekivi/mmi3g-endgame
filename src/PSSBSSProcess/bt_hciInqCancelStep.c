/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciTmr {
    char pad0[0x20];
    void (*cb)(unsigned char ev, int len, unsigned char *p);
};

extern struct bt_hciTmr bt_hciTmrA __asm__("d_083d6ea8");
extern unsigned char bt_hciTmrEv __asm__("d_083d6ecc");

void bt_hciCmdComplete(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ebfb0");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");
void bt_hciInqDone(void) __asm__("FUN_081ec208");

void bt_hciInqCancelStep(unsigned char step) __asm__("FUN_081ed014");

void bt_hciInqCancelStep(unsigned char step)
{
    switch (step) {
    case 1:
        bt_hciTmrA.cb = bt_hciCmdComplete;
        bt_hciTmrEv = 14;
        bt_hciSend(0x402, 0);
        return;
    case 3:
    case 4:
        bt_hciInqDone();
        break;
    }
    bt_hciClear();
}
