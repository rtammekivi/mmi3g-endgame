/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt_ch.h"

struct avdt_chRecvEv {
    unsigned char type;
    unsigned char f1[3];
    int r;
    unsigned char label;
    unsigned char msg;
    unsigned char pkt;
    unsigned char fb;
    unsigned short n;
    unsigned char cnt;
    unsigned char ff;
    unsigned short len;
    unsigned char f12[6];
    unsigned char *p;
};

unsigned short bt_getBE16(unsigned char *p) __asm__("FUN_081ea024");
void bt_timerStop(void *t, int lock) __asm__("FUN_081e9984");

void avdt_chRecv(struct avdt_ch *ch, unsigned char *p, unsigned short len, unsigned char f) __asm__("FUN_08222b74");

void avdt_chRecv(struct avdt_ch *ch, unsigned char *p, unsigned short len, unsigned char f)
{
    struct avdt_chRecvEv ev;
    unsigned short n = 0;
    unsigned char off = 0;
    int msg;
    int label;
    unsigned char pkt;
    int type;

    msg = p[0] & 3;
    pkt = (p[0] & 0xc) >> 2;
    label = p[0] >> 4;
    type = 3;

    switch (pkt) {
    case 0:
        ch->rstate = 0;
        ch->rcnt = 0;
        if (f == 1)
            n = p[1];
        else
            n = bt_getBE16(p + 1);
        ch->rlen = n;
        off += f + 1;
        break;
    case 1:
        ch->rstate = 1;
        ch->rcnt = p[1] - 1;
        if (f == 1)
            n = p[2];
        else
            n = bt_getBE16(p + 2);
        ch->rlen = n;
        off += f + 2;
        break;
    case 2:
        n = ch->rlen;
        if (ch->rcnt == 0) {
            ch->rstate = 0;
            type = 7;
            goto out;
        }
        ch->rcnt--;
        off++;
        break;
    case 3:
        ch->rstate = 0;
        n = ch->rlen;
        if (--ch->rcnt != 0) {
            type = 6;
            goto out;
        }
        off++;
        break;
    default:
        ch->rstate = 0;
        type = 4;
        goto out;
    }
    if (msg == 0)
        goto out;
    if ((unsigned char)(msg - 2) <= 1) {
        if (ch->rcnt == 0 && ch->armed != 0) {
            ch->armed = 0;
            bt_timerStop(ch->timer, 1);
        }
    } else {
        ch->rstate = 0;
        type = 5;
    }
out:
    ev.label = label;
    ev.type = type;
    ev.r = 0;
    ev.msg = msg;
    ev.pkt = pkt;
    ev.n = n;
    ev.cnt = ch->rcnt;
    p += off;
    ev.p = p;
    ev.len = len - off;
    ((void (*)(struct avdt_ch *, struct avdt_chRecvEv *))ch->cb)(ch, &ev);
}
