/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_chSendFrame(unsigned char type, unsigned char a, unsigned char b) __asm__("FUN_081f57e0");
void bt_muxRxResume(unsigned char m) __asm__("FUN_081f60ac");
void bt_chEvent(struct bt_ch *c, void *a, unsigned char r, int b) __asm__("FUN_081f78d0");
void bt_dlcClose(unsigned char m, unsigned char j) __asm__("FUN_081f7af0");
void bt_muxClose(unsigned char m) __asm__("FUN_081f7d74");

void bt_chDiscingEvent(struct bt_ch *c, unsigned char ctl) __asm__("FUN_081f6774");

void bt_chDiscingEvent(struct bt_ch *c, unsigned char ctl)
{
    switch (ctl) {
    case 83:
        bt_chSendFrame(115, c->f51, c->f53);
    case 15:
    case 31:
    case 115:
        bt_muxRxResume(c->f51);
        if (bt_glob.mux[c->f51].f100 == 1)
            bt_muxClose(c->f51);
        else
            bt_dlcClose(c->f51, c->f52);
        break;
    case 6:
        if (bt_glob.mux[c->f51].peer->f10)
            bt_chEvent(c, bt_glob.mux[c->f51].f118, 6, 0);
        break;
    case 63:
        bt_muxClose(c->f51);
        break;
    }
}
