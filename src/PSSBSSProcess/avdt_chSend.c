/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt_ch.h"

int avdt_chSendFrag(struct avdt_ch *ch) __asm__("FUN_08222d38");
void avdt_chTimeout(struct avdt_chTimer *t) __asm__("FUN_082230c0");
void bt_timerStart(void *t, int ms, int lock) __asm__("FUN_081e99e8");

int avdt_chSend(struct avdt_ch *ch, struct avdt_pkt *p) __asm__("FUN_08222ee0");

int avdt_chSend(struct avdt_ch *ch, struct avdt_pkt *p)
{
    int ret = 5;
    int hdr;
    struct avdt_pkt *cur;

    if (ch->busy == 0) {
        ch->off = 0;
        ch->cur = p;
        hdr = p->hdr ? (unsigned char)(p->hdr + 3) : 2;
        cur = ch->cur;
        if (cur->len <= 0x2a0 - hdr) {
            ch->frag = 1;
            ch->chunk = cur->len;
        } else {
            ch->frag = (cur->len + hdr) / 671 + 1;
            if ((unsigned short)((cur->len + hdr) % 671) == 0)
                ch->frag--;
            ch->chunk = 671;
        }
        ret = avdt_chSendFrag(ch);
        if (ret == 2) {
            ch->busy = 1;
            if (p->nowait == 0) {
                ch->tmoCb = avdt_chTimeout;
                ch->armed = (int)ch;
                bt_timerStart(ch->timer, ch->tmo, 1);
            }
        }
    } else if (dl_contains(&ch->q, &p->dl) == 0) {
        dl_insertTail(&ch->q, &p->dl);
        ret = 2;
    }
    return ret;
}
