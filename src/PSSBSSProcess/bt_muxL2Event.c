/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_l2Send(unsigned short cid, unsigned char *f) __asm__("FUN_08227e14");
int bt_dlcFind(unsigned char m, unsigned char dlci, unsigned char *p) __asm__("FUN_081f740c");
void bt_timerStart(void *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");

void bt_muxL2Event(unsigned char m, unsigned char *p) __asm__("FUN_081f5654");

void bt_muxL2Event(unsigned char m, unsigned char *p)
{
    unsigned char dlci;

    if (bt_l2Send(bt_glob.mux[m].cid, p) != 2)
        return;
    dlci = p[0x36] >> 2;
    if (p[0x37] == 63 && dlci != 0) {
        bt_dlcFind(m, dlci, &bt_glob.mux[m].f10b);
        bt_timerStart(bt_glob.mux[m].tmr, 60000, 1);
    } else
        bt_timerStart(bt_glob.mux[m].tmr, 20000, 1);
    bt_glob.mux[m].flags |= 0x40;
}
