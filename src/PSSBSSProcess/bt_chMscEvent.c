/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_chSendMscSig(struct bt_ch *c, unsigned char sig, unsigned char brk, unsigned char type) __asm__("FUN_081f489c");
void bt_chEvent(struct bt_ch *c, void *a, unsigned char r, int b) __asm__("FUN_081f78d0");
void bt_dlcClose(unsigned char m, unsigned char j) __asm__("FUN_081f7af0");
void bt_muxClose(unsigned char m) __asm__("FUN_081f7d74");
int bt_chSendFrame(unsigned char type, unsigned char a, unsigned char b) __asm__("FUN_081f57e0");

void bt_chMscEvent(struct bt_ch *c, unsigned char ctl) __asm__("FUN_081f5bf8");

void bt_chMscEvent(struct bt_ch *c, unsigned char ctl)
{
    if (ctl == 6) {
        if (bt_glob.mux[c->f51].peer->ctl == 115) {
            if (!(bt_glob.mux[c->f51].flags & 0x80) && c->f7a == 0)
                c->f79 |= 2;
            if (bt_chSendMscSig(c, c->f79, 0, 2) == 2) {
                bt_glob.dlc[c->f51][c->f52].flags &= ~2;
                c->st = 1;
                bt_glob.dlc[c->f51][c->f52].flags |= 0x40;
                bt_chEvent(c, 0, 2, 0);
            } else
                bt_dlcClose(c->f51, c->f52);
        } else
            bt_dlcClose(c->f51, c->f52);
    } else if (ctl == 83) {
        c->st = 5;
        bt_chEvent(c, 0, 3, 0);
        bt_chSendFrame(115, c->f51, c->f53);
    } else
        bt_muxClose(c->f51);
}
