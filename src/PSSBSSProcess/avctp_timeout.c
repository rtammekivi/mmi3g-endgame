/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avctp.h"

struct avctp_timer {
    unsigned char f0[8];
    struct avctp *c;
};

void bt_timerStart(struct avctp_timer *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");
int avct_send(struct avct_chan *c, struct avct_pkt *b) __asm__("FUN_0821b2cc");
void avctp_event(struct avctp *c, unsigned char type) __asm__("FUN_0821fdf4");
int avctp_disconnect(struct avctp *c) __asm__("FUN_0821f7c0");
unsigned char avctp_allocLabel(struct avctp *c) __asm__("FUN_0821f7e4");

void avctp_timeout(struct avctp_timer *t) __asm__("FUN_0821fe58");

void avctp_timeout(struct avctp_timer *t)
{
    struct avctp *c = t->c;
    unsigned short *kp = &c->key;
    unsigned short key = *kp;
    unsigned char *sp = &c->kstate;

    switch (*sp) {
    case 0x66:
        avctp_event(c, 11);
        *sp = 0x67;
        bt_timerStart(t, 1700, 1);
        return;
    case 0x67:
        avctp_event(c, 12);
        *kp = key;
        *sp = 0x65;
        return;
    case 2:
        c->pkt.len = 0;
        c->pkt.f8 = avctp_allocLabel(c);
        if ((key & 0xff7f) == 0x17e || (key & 0xff7f) == 0x27e)
            c->pkt.f14 = 7;
        if (avct_send(&c->ch, &c->pkt) != 2)
            avctp_disconnect(c);
        *sp = 3;
        return;
    default:
        return;
    }
}
