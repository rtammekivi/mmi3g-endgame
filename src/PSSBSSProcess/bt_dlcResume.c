/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_timerStop(void *t, int lock) __asm__("FUN_081e9984");
void bt_chCreditSend(struct bt_dlcCh *c) __asm__("FUN_081f74bc");
void bt_muxResume(unsigned char m) __asm__("FUN_081f7830");
void bt_chEvent(struct bt_dlcCh *c, int a, unsigned char r, int b) __asm__("FUN_081f78d0");

void bt_dlcResume(unsigned char m, unsigned char j, unsigned char r) __asm__("FUN_081f4364");

void bt_dlcResume(unsigned char m, unsigned char j, unsigned char r)
{
    if ((bt_glob.dlc[m][j].flags & 0x40) && r == 13) {
        bt_timerStop(bt_glob.dlc[m][j].ch->tmr, 1);
        bt_glob.dlc[m][j].flags &= ~0x40;
        bt_chCreditSend(bt_glob.dlc[m][j].ch);
        bt_muxResume(m);
    } else if (bt_glob.dlc[m][j].flags & 2) {
        bt_timerStop(bt_glob.dlc[m][j].ch->tmr, 1);
        bt_glob.dlc[m][j].flags &= ~2;
        bt_chCreditSend(bt_glob.dlc[m][j].ch);
        bt_chEvent(bt_glob.dlc[m][j].ch, 0, r, 0);
    }
}
