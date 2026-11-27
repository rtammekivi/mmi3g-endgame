/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

struct bt_hciTmr {
    char pad0[0x20];
    void (*cb)(unsigned char ev, int len, unsigned char *p);
};

extern struct bt_hciTmr bt_hciTmrA __asm__("d_083d6ea8");
extern unsigned char bt_hciTmrEv __asm__("d_083d6ecc");

void bt_hciCmdComplete(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ebfb0");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");

void bt_hciLinkPolicyStep(unsigned char step) __asm__("FUN_081ece24");

void bt_hciLinkPolicyStep(unsigned char step)
{
    switch (step) {
    case 1:
        bt_hciTmrA.cb = bt_hciCmdComplete;
        bt_hciTmrEv = 14;
        {
            struct bt_glob *g = &bt_glob;

            le16_put(&g->f63, g->f20ee);
        }
        bt_hciSend(0x80f, 2);
        return;
    case 3:
    case 4:
        bt_glob.cmd[2].op = 0;
        break;
    }
    bt_hciClear();
}
