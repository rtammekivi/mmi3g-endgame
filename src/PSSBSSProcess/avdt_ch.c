/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt_ch.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void bt_timerStop(void *t, int lock) __asm__("FUN_081e9984");

void avdt_chOpen(struct avdt_ch *ch, unsigned short cid, void (*cb)(struct avdt_ch *ch, struct avdt_chEv *e), int tmo) __asm__("FUN_08222afc");
void avdt_chClose(struct avdt_ch *ch) __asm__("FUN_08222b44");

void avdt_chOpen(struct avdt_ch *ch, unsigned short cid, void (*cb)(struct avdt_ch *ch, struct avdt_chEv *e), int tmo)
{
    bt_memset(ch, 0, sizeof(*ch));
    ch->q.next = ch->q.prev = &ch->q;
    ch->cid = cid;
    ch->cb = cb;
    ch->tmo = tmo;
}

void avdt_chClose(struct avdt_ch *ch)
{
    if (ch->armed != 0) {
        ch->armed = 0;
        bt_timerStop(ch->timer, 1);
    }
}
