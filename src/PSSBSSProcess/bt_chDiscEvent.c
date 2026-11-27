/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_chSendFrame(unsigned char type, unsigned char a, unsigned char b) __asm__("FUN_081f57e0");
void bt_dlcClose(unsigned char m, unsigned char j) __asm__("FUN_081f7af0");
void bt_muxClose(unsigned char m) __asm__("FUN_081f7d74");
void bt_muxDmReply(unsigned char m, unsigned char *p) __asm__("FUN_081f5888") __attribute__((nothrow));

void bt_chDiscEvent(struct bt_ch *c, unsigned char ctl) __asm__("FUN_081f5b60");

void bt_chDiscEvent(struct bt_ch *c, unsigned char ctl)
{
    if (c->req.f14 == 1) {
        if (ctl == 83) {
            bt_chSendFrame(115, c->f51, c->f53);
            bt_dlcClose(c->f51, c->f52);
        } else
            bt_muxClose(c->f51);
    } else
        bt_muxDmReply(c->f51, bt_glob.mux[c->f51].f11c);
}
