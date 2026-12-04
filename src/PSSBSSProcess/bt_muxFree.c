/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_timerStop(struct bt_timer *t, int lock) __asm__("FUN_081e9984");
void bt_dlcClose(unsigned char m, unsigned char j) __asm__("FUN_081f7af0");

void bt_muxFree(unsigned char m) __asm__("FUN_081f7cc4");

static __inline__ void closeAll(unsigned char m)
{
    unsigned int j;

    for (j = 0; j <= 15; j++)
        if (bt_glob.dlc[m][j].flags & 1)
            bt_dlcClose(m, j);
}

void bt_muxFree(unsigned char m)
{
    struct bt_mux *p = &bt_glob.mux[m];
    unsigned char f = bt_glob.mux[m].flags;

    if (!(f & 2))
        return;
    if (f & 0x40)
        bt_timerStop(bt_glob.mux[m].tmr, 1);
    bt_glob.mux[m].flags = 0;
    bt_glob.mux[m].f123 = 0;
    if (bt_glob.mux[m].f100 == 0)
        return;
    closeAll(m);
}
