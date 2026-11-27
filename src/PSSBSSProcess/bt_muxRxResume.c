/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_timerStop(void *t, int lock) __asm__("FUN_081e9984");
unsigned char *dl_pop(struct dl *h) __asm__("FUN_081ea14a");
void bt_muxL2Event(unsigned char m, unsigned char *p) __asm__("FUN_081f5654");

void bt_muxRxResume(unsigned char m) __asm__("FUN_081f60ac");

void bt_muxRxResume(unsigned char m)
{
    bt_glob.mux[m].flags &= ~0x40;
    bt_timerStop(bt_glob.mux[m].tmr, 1);
    {
        struct dl *q = &bt_glob.mux[m].rxPend;

        if (q->next != q)
            bt_muxL2Event(m, dl_pop(q));
    }
}
