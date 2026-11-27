/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

void bt_chEvent(struct bt_ch *c, void *a, unsigned char r, int b) __asm__("FUN_081f78d0");
void bt_dlcClose(unsigned char m, unsigned char j) __asm__("FUN_081f7af0");
void bt_muxClose(unsigned char m) __asm__("FUN_081f7d74");
int bt_chSendFrame(unsigned char type, unsigned char a, unsigned char b) __asm__("FUN_081f57e0");
int bt_dlcDisc(unsigned char m, unsigned char j) __asm__("FUN_081f7468");

void bt_chOpenEvent(struct bt_ch *c, unsigned char ctl) __asm__("FUN_081f5d40");

void bt_chOpenEvent(struct bt_ch *c, unsigned char ctl)
{
    switch (ctl) {
    case 83:
        c->st = 5;
        bt_chEvent(c, 0, 3, 0);
        bt_chSendFrame(115, c->f51, c->f53);
        break;
    case 6:
        bt_chEvent(c, bt_glob.mux[c->f51].f118, 6, 0);
        break;
    case 239:
    case 255:
        if (bt_glob.mux[c->f51].f120 <= (unsigned short)c->mtu)
            bt_chEvent(c, 0, 5, 0);
        else if (bt_dlcDisc(c->f51, c->f52) != 2)
            bt_muxClose(c->f51);
        break;
    case 15:
    case 31:
        if (bt_glob.mux[c->f51].f100 != 1)
            bt_dlcClose(c->f51, c->f52);
        else
            bt_muxClose(c->f51);
        break;
    case 63:
        bt_muxClose(c->f51);
        break;
    }
}
