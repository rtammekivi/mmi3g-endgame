/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_chSendMscSig(struct bt_ch *c, unsigned char sig, unsigned char brk, unsigned char type) __asm__("FUN_081f489c");
void bt_muxRxResume(unsigned char m) __asm__("FUN_081f60ac");
void bt_chEvent(struct bt_ch *c, void *a, unsigned char r, int b) __asm__("FUN_081f78d0");
void bt_dlcClose(unsigned char m, unsigned char j) __asm__("FUN_081f7af0");
void bt_muxClose(unsigned char m) __asm__("FUN_081f7d74");
void bt_muxDmReply(unsigned char m, unsigned char *p) __asm__("FUN_081f5888") __attribute__((nothrow));

void bt_chUaEvent(struct bt_ch *c, unsigned char ctl) __asm__("FUN_081f6870");

void bt_chUaEvent(struct bt_ch *c, unsigned char ctl)
{
    switch (ctl) {
    case 115:
        bt_muxRxResume(c->f51);
        if (!(bt_glob.mux[c->f51].flags & 0x80) && c->f7a == 0)
            c->f79 |= 2;
        if (bt_chSendMscSig(c, c->f79, 0, 2) == 2) {
            bt_glob.dlc[c->f51][c->f52].flags &= ~2;
            c->st = 1;
            bt_glob.dlc[c->f51][c->f52].flags |= 0x40;
            bt_chEvent(c, 0, 2, 0);
        } else
            bt_dlcClose(c->f51, c->f52);
        break;
    case 15:
    case 31:
        bt_muxRxResume(c->f51);
        if (bt_glob.mux[c->f51].f100 == 1)
            bt_muxClose(c->f51);
        else
            bt_dlcClose(c->f51, c->f52);
        break;
    case 63:
        bt_muxDmReply(c->f51, bt_glob.mux[c->f51].f11c);
        break;
    case 83:
    case 239:
    case 255:
        bt_muxClose(c->f51);
        break;
    }
}
