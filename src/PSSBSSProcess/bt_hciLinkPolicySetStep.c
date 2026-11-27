/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

struct bt_lnkPolReq {
    char pad0[0x64];
    unsigned short handle;
    char pad66[0xc];
    unsigned short policy;
};

void bt_hciCmdComplete(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081ebfb0");
void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");
void bt_hciClear(void) __asm__("FUN_081ebf88");

void bt_hciLinkPolicySetStep(unsigned char step) __asm__("FUN_081edcd4");

void bt_hciLinkPolicySetStep(unsigned char step)
{
    struct bt_glob *g = &bt_glob;
    struct bt_lnkPolReq *r = g->cur;

    if (step == 1) {
        g->tmrCb = (void *)bt_hciCmdComplete;
        g->tmrEv = 14;
        le16_put(&g->f63, r->handle);
        le16_put(&g->f63 + 2, r->policy);
        bt_hciSend(0x80d, 4);
        return;
    }
    bt_hciClear();
}
