/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt_ch.h"

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_putBE16(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
int bt_l2Send(unsigned short cid, void *f) __asm__("FUN_08227e14");

int avdt_chSendFrag(struct avdt_ch *ch) __asm__("FUN_08222d38");

int avdt_chSendFrag(struct avdt_ch *ch)
{
    struct avdt_pkt *pkt = ch->cur;
    struct avdt_pkt *q;
    unsigned char lbl;
    unsigned char *p;
    unsigned char hl;
    int n;
    int r;
    unsigned short *l;

    if (pkt->nowait == 0 && pkt->sig != 0)
        lbl = pkt->label;
    else
        lbl = ch->cur->label;
    if (ch->busy == 0) {
        if (ch->frag > 1) {
            p = ch->pkt.hdr + sizeof(ch->pkt.hdr);
            q = ch->cur;
            if (q->hdr != 0) {
                p -= q->hdr;
                bt_memcpy(p, q->hbuf, q->hdr);
            }
            q = ch->cur;
            if (q->sigLen == 2) {
                p -= 2;
                bt_putBE16(p, q->sig);
            } else
                *--p = q->sig;
            *--p = ch->frag;
            *--p = (lbl << 4) + 4;
            *p += ch->cur->nowait;
            hl = ch->pkt.hdr + sizeof(ch->pkt.hdr) - p;
        } else {
            p = ch->pkt.hdr + sizeof(ch->pkt.hdr);
            q = ch->cur;
            if (q->hdr != 0) {
                p -= q->hdr;
                bt_memcpy(p, q->hbuf, q->hdr);
            }
            q = ch->cur;
            if (q->sigLen == 2) {
                p -= 2;
                bt_putBE16(p, q->sig);
            } else
                *--p = q->sig;
            *--p = lbl << 4;
            *p += ch->cur->nowait;
            hl = ch->pkt.hdr + sizeof(ch->pkt.hdr) - p;
        }
    } else {
        p = &ch->pkt.hdr[sizeof(ch->pkt.hdr) - 1];
        *p = lbl << 4;
        if (ch->frag > 1)
            *p += 8;
        else
            *p += 12;
        *p += ch->cur->nowait;
        hl = ch->pkt.hdr + sizeof(ch->pkt.hdr) - p;
    }
    ch->pkt.hlen = hl;
    if (ch->cur->data != 0)
        ch->pkt.data = ch->cur->data + ch->off;
    l = &ch->pkt.len;
    n = ch->cur->len - ch->off;
    if (n > ch->chunk)
        n = ch->chunk;
    *l = n;
    if (*l + hl > 672)
        *l = 672 - hl;
    r = bt_l2Send(ch->cid, &ch->pkt);
    if (r == 2) {
        ch->off += ch->pkt.len;
        ch->frag--;
    }
    return r;
}
