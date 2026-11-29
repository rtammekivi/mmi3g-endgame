/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciTmr {
    char pad0[0x20];
    void (*cb)(unsigned char ev, int len, unsigned char *p);
};

extern struct bt_hciTmr bt_hciTmrA __asm__("d_083d6ea8");
extern unsigned char bt_hciTmrEv __asm__("d_083d6ecc");

void bt_hciCmdStatus(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ec048") __attribute__((nothrow));
int bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70") __attribute__((nothrow));
void bt_hciClear(void) __asm__("FUN_081ebf88") __attribute__((nothrow));
void bt_hciScanOff(void) __asm__("FUN_081ec1d0") __attribute__((nothrow));
void bt_hciInqStarted(void) __asm__("FUN_081efb94");

void bt_hciInqStep(unsigned char step) __asm__("FUN_081ed074");

void bt_hciInqStep(unsigned char step)
{
    unsigned char *p;
    unsigned int lap;
    struct bt_glob *g;

    switch (step) {
    case 1:
        bt_hciTmrA.cb = bt_hciCmdStatus;
        g = &bt_glob;
        bt_hciTmrEv = 15;
        p = &g->f63;
        lap = g->lap;
        *p++ = lap;
        lap >>= 8;
        *p++ = lap;
        lap >>= 8;
        g->f65 = lap;
        p++;
        *p++ = g->inqLen;
        *p = g->inqNum;
        bt_hciSend(0x401, 5);
        bt_hciInqStarted();
        return;
    case 3:
        if (bt_glob.f31)
            bt_hciScanOff();
        break;
    }
    bt_hciClear();
}
