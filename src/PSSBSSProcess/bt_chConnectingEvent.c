/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

void bt_muxClose(unsigned char m) __asm__("FUN_081f7d74");
void bt_muxDmReply(unsigned char m, unsigned char *p) __asm__("FUN_081f5888");
void bt_chStartEvent(struct bt_ch *c, int ev) __asm__("FUN_081f5f74");

void bt_chConnectingEvent(struct bt_ch *c, unsigned char ctl) __asm__("FUN_081f6014");

void bt_chConnectingEvent(struct bt_ch *c, unsigned char ctl)
{
    switch (ctl) {
    case 63:
        bt_muxDmReply(c->f51, bt_glob.mux[c->f51].f11c);
        break;
    case 83:
    case 115:
    case 239:
    case 255:
        bt_muxClose(c->f51);
        break;
    case 15:
    case 31:
        bt_chStartEvent(c, 0);
        break;
    }
}
