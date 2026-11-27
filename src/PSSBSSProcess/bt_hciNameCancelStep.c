/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciAddrReq {
    char pad0[0x14];
    unsigned char addr[6];
};

void bt_hciCmdComplete(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ebfb0");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");

void bt_hciNameCancelStep(unsigned char step) __asm__("FUN_081edef0");

void bt_hciNameCancelStep(unsigned char step)
{
    struct bt_glob *g = &bt_glob;
    struct bt_hciAddrReq *r = g->cur;

    if (step == 1) {
        g->tmrCb = (void *)bt_hciCmdComplete;
        g->tmrEv = 14;
        bt_memcpy(&g->f63, r->addr, 6);
        bt_hciSend(0x41a, 6);
        return;
    }
    bt_hciClear();
}
