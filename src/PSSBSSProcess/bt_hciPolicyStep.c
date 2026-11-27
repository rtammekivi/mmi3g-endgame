/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

struct bt_hciPolReq {
    char pad0[8];
    unsigned char busy;
    char pad9[0x37];
    unsigned short handle;
    char pad42[4];
    unsigned short policy;
};

void bt_hciCmdComplete(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ebfb0");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");

void bt_hciPolicyStep(unsigned char step) __asm__("FUN_081edf4c");

void bt_hciPolicyStep(unsigned char step)
{
    struct bt_glob *g = &bt_glob;
    struct bt_hciPolReq *r = g->cur;

    switch (step) {
    case 1:
        g->tmrCb = (void *)bt_hciCmdComplete;
        g->tmrEv = 15;
        le16_put(&g->f63, r->handle);
        le16_put(&g->f63 + 2, r->policy);
        bt_hciSend(0x40f, 4);
        return;
    case 3:
    case 4:
        ((struct bt_hciPolReq *)bt_glob.cur)->busy = 0;
        break;
    }
    bt_hciClear();
}
