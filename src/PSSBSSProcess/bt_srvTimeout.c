/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"
#include "bttimer.h"

int bt_srvFind(unsigned char m, unsigned char srv, struct bt_ch **pc) __asm__("FUN_081f6d70");
void bt_timerStart(struct bt_timer *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");
void bt_chReset(struct bt_ch *c) __asm__("FUN_081f6d44");

void bt_srvTimeout(struct bt_timer *t) __asm__("FUN_081f6e34");

void bt_srvTimeout(struct bt_timer *t)
{
    struct bt_ch *c;
    unsigned char m = (unsigned short)(int)t->owner >> 8;

    if (bt_srvFind(m, (int)t->owner, &c) != 0)
        return;
    if (bt_glob.mux[m].f110->st == 1 || bt_glob.mux[m].f110->st == 3)
        bt_timerStart(t, 60000, 1);
    else
        bt_chReset(c);
}
