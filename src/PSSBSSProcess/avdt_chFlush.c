/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "avdt_ch.h"

void *dl_pop(struct dl *h) __asm__("FUN_081ea14a");
void bt_timerStop(void *t, int lock) __asm__("FUN_081e9984");
int avdt_chSendPkt(struct avdt_ch *ch, void *b) __asm__("FUN_08222ee0");
int avdt_chSendFrag(struct avdt_ch *ch) __asm__("FUN_08222d38");

void avdt_chFlush(struct avdt_ch *ch) __asm__("FUN_08222ff0");
void avdt_chTimeout(struct avdt_chTimer *t) __asm__("FUN_082230c0");

void avdt_chFlush(struct avdt_ch *ch)
{
    struct avdt_chEv ev;
    void *b;
    int r;

    ev.r = 0;
    if (ch->busy != 1)
        return;
    if (ch->frag == 0) {
        ch->busy = 0;
        ev.type = 0;
        ev.p = ch->cur;
        ch->cb(ch, &ev);
        while (ch->q.next != &ch->q) {
            b = dl_pop(&ch->q);
            r = avdt_chSendPkt(ch, b);
            if (r == 2)
                return;
            ev.type = 2;
            ev.r = r;
            ev.p = b;
            ch->cb(ch, &ev);
        }
    } else {
        r = avdt_chSendFrag(ch);
        if (r != 2) {
            if (ch->armed != 0) {
                ch->armed = 0;
                bt_timerStop(ch->timer, 1);
            }
            ch->busy = 0;
            ev.type = 2;
            ev.r = r;
            ch->cb(ch, &ev);
        }
    }
}

void avdt_chTimeout(struct avdt_chTimer *t)
{
    struct avdt_ch *ch = t->ch;
    struct avdt_chEv ev;

    ch->armed = 0;
    ch->busy = 0;
    ev.type = 1;
    ev.p = ch->cur;
    ev.r = 0;
    ch->cb(ch, &ev);
}
