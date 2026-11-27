/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_timerStart(struct bt_timer *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");
void bt_timerStop(struct bt_timer *t, int lock) __asm__("FUN_081e9984");
void bt_l2chEvent(struct bt_l2ch *c, int ev) __asm__("FUN_08228bd8");
void bt_l2sigTimeout(struct bt_timer *t) __asm__("FUN_08229ba8");
void bt_l2sigSent(struct bt_l2ch *c) __asm__("FUN_08229c08");
void bt_l2cfgTimer(struct bt_l2ch *c) __asm__("FUN_08229c34");
void bt_l2timerStop(struct bt_l2ch *c) __asm__("FUN_08229c74");

void bt_l2sigTimeout(struct bt_timer *t)
{
    struct bt_l2ch *c = (struct bt_l2ch *)((char *)t - 8);
    int ev;

    if (c->flags & 4)
        ev = 16;
    else if (c->flags & 8)
        ev = 17;
    else
        return;
    if (c->lnk->mode != 0) {
        bt_timerStart(t, 1000, 1);
        return;
    }
    c->flags &= ~0xc;
    bt_l2chEvent(c, ev);
}

void bt_l2sigSent(struct bt_l2ch *c)
{
    c->tmr.cb = bt_l2sigTimeout;
    c->flags |= 4;
    bt_timerStart(&c->tmr, 30000, 1);
}

void bt_l2cfgTimer(struct bt_l2ch *c)
{
    c->tmr.cb = bt_l2sigTimeout;
    c->flags |= 8;
    if (c->st == 3)
        bt_timerStart(&c->tmr, 300000, 1);
    else
        bt_timerStart(&c->tmr, 150000, 1);
}

void bt_l2timerStop(struct bt_l2ch *c)
{
    c->flags &= ~0xc;
    bt_timerStop(&c->tmr, 1);
}
