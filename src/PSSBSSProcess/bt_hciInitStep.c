/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciTmr {
    char pad0[0x20];
    void (*cb)(unsigned char ev, int len, unsigned char *p);
};

extern struct bt_hciTmr bt_hciTmrA __asm__("d_083d6ea8");
extern unsigned char bt_hciTmrEv __asm__("d_083d6ecc");

void bt_hciCmdComplete(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ebfb0");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");

void bt_hciInitStep(unsigned char step) __asm__("FUN_081ecca4");

void bt_hciInitStep(unsigned char step)
{
    signed char b;

    switch (step) {
    case 1:
        bt_hciTmrA.cb = bt_hciCmdComplete;
        bt_hciTmrEv = 14;
        bt_memcpy(&bt_glob.f63, bt_glob.f2126, 10);
        bt_hciSend(0xc3f, 10);
        return;
    case 3:
    case 4:
        b = bt_glob.f2130;
        if (b < 0) {
            b &= 0x7f;
            bt_glob.f2130 = b;
            if (b == 0)
                bt_glob.f63 = 0;
            else
                bt_glob.f63 = 1;
            bt_hciSend(0xc49, 1);
            return;
        }
        bt_glob.f20d4 = 0;
        break;
    }
    bt_hciClear();
}
