/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

void bt_chEvent(struct bt_ch *c, void *a, unsigned char r, int b) __asm__("FUN_081f78d0");
void bt_dlcClose(unsigned char m, unsigned char j) __asm__("FUN_081f7af0");
void bt_muxClose(unsigned char m) __asm__("FUN_081f7d74");

void bt_chMuxEvent(struct bt_ch *c, unsigned char ev) __asm__("FUN_081f55e0");

void bt_chMuxEvent(struct bt_ch *c, unsigned char ev)
{
    if (ev == 6) {
        if (bt_glob.mux[c->f51].peer->f10)
            bt_chEvent(c, bt_glob.mux[c->f51].f118, 6, 0);
        else
            bt_dlcClose(c->f51, c->f52);
    } else
        bt_muxClose(c->f51);
}
