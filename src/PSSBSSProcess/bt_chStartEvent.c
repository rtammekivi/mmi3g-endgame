/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_dlcSendFrame(unsigned char ctl, unsigned char m, unsigned char j) __asm__("FUN_081f5ea0");
void bt_dlcClose(unsigned char m, unsigned char j) __asm__("FUN_081f7af0");
void bt_muxClose(unsigned char m) __asm__("FUN_081f7d74");

void bt_chStartEvent(struct bt_ch *c, int ev) __asm__("FUN_081f5f74");

void bt_chStartEvent(struct bt_ch *c, int ev)
{
    int r;

    if (ev == 1) {
        r = bt_dlcSendFrame(63, c->f51, c->f52);
        if (r == 2)
            c->st = r;
        else
            bt_dlcClose(c->f51, c->f52);
    } else if (bt_glob.mux[c->f51].f100 == 1)
        bt_muxClose(c->f51);
    else
        bt_dlcClose(c->f51, c->f52);
}
