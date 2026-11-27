/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

void bt_timerStart(struct bt_timer *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");
int bt_dlcDisc(unsigned char m, unsigned char j) __asm__("FUN_081f7468");
void bt_muxClose(unsigned char m) __asm__("FUN_081f7d74");

void bt_muxTimeout(struct bt_timer *t) __asm__("FUN_081f7dc0");

void bt_muxTimeout(struct bt_timer *t)
{
    unsigned int m = (unsigned short)(int)t->owner >> 8;
    unsigned char j = (int)t->owner;
    struct bt_ch *c;

    if (bt_glob.mux[m].f110->st == 1 || bt_glob.mux[m].f110->st == 3) {
        bt_timerStart(t, 20000, 1);
        return;
    }
    if (j != 0xff)
        bt_glob.dlc[m][j].flags &= ~2;
    else
        bt_glob.mux[m].flags &= ~0x40;
    if (j == 0xff) {
        c = (struct bt_ch *)bt_glob.dlc[m][bt_glob.mux[m].f10b].ch;
        if (c != 0 && c->st == 2) {
            bt_glob.mux[m].flags &= ~0x40;
            bt_dlcDisc(m, bt_glob.mux[m].f10b);
            return;
        }
    }
    bt_muxClose(m);
}
