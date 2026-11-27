/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avctp.h"

extern const unsigned char avctp_btsig[3] __asm__("d_08390c4c");

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_timerStop(void *t, int lock) __asm__("FUN_081e9984");
int avct_send(struct avct_chan *c, struct avct_pkt *b) __asm__("FUN_0821b2cc");
int avctp_disconnect(struct avctp *c) __asm__("FUN_0821f7c0");
unsigned char avctp_allocLabel(struct avctp *c) __asm__("FUN_0821f7e4");
void avctp_keyEvent(struct avctp *c, unsigned char label, unsigned short key) __asm__("FUN_0821f93c");

void avctp_kick(struct avctp *c) __asm__("FUN_0821f988");

void avctp_kick(struct avctp *c)
{
    unsigned short n = (c->ktail - c->khead + 15) % 15;
    unsigned short key;
    int r;

    if (n == 0)
        return;
    key = c->keys[c->khead % 15];
    switch (c->kstate) {
    case 1:
        c->f280[4] = key;
        c->pkt.len = 0;
        if ((key & 0xff7f) == 0x17e) {
            c->f280[5] = 5;
            bt_memcpy(&c->f280[6], avctp_btsig, 3);
            c->f280[9] = 0;
            c->f280[10] = 0;
            c->pkt.f14 = 7;
        } else if ((key & 0xff7f) == 0x27e) {
            c->f280[5] = 5;
            bt_memcpy(&c->f280[6], avctp_btsig, 3);
            c->f280[9] = 0;
            c->f280[10] = 1;
            c->pkt.f14 = 7;
        } else {
            c->f280[5] = 0;
        }
        c->pkt.f8 = avctp_allocLabel(c);
        r = avct_send(&c->ch, &c->pkt);
        if (r == 2) {
            c->kstate = 3;
            return;
        }
        if (r == 5)
            return;
        avctp_disconnect(c);
        return;
    case 2:
        if (n <= 1)
            return;
        bt_timerStop(&c->timer, 1);
        c->f280[4] = key | 0x80;
        c->pkt.len = 0;
        if ((key & 0xff7f) == 0x17e) {
            c->f280[5] = 5;
            bt_memcpy(&c->f280[6], avctp_btsig, 3);
            c->f280[9] = 0;
            c->f280[10] = 0;
            c->pkt.f14 = 7;
        } else if ((key & 0xff7f) == 0x27e) {
            c->f280[5] = 5;
            bt_memcpy(&c->f280[6], avctp_btsig, 3);
            c->f280[9] = 0;
            c->f280[10] = 1;
            c->pkt.f14 = 7;
        } else {
            c->f280[5] = 0;
        }
        c->pkt.f8 = avctp_allocLabel(c);
        if (avct_send(&c->ch, &c->pkt) != 2)
            avctp_disconnect(c);
        c->kstate = 4;
        return;
    case 5:
        if (n <= 1)
            return;
        c->khead = (c->khead + 2) % 15;
        c->kstate = 1;
        avctp_keyEvent(c, 0xf0, (unsigned char)key | 0x80);
        return;
    }
}
