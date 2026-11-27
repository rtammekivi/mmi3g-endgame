/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avctp.h"

int avct_send2(struct avct_chan *c, struct avct_pkt *b) __asm__("FUN_0821b348");
int obex_linkClose(struct obex_link *l) __asm__("FUN_081e7d80");
int obex_linkRemove(struct obex_link *l) __asm__("FUN_081e7bb8");
void avctp_linkEvent(struct obex_link *l, unsigned char ev, int arg) __asm__("FUN_0821f8ec");
int avctp_open(struct avctp *c, int a) __asm__("FUN_082228b4");

int avctp_send(struct avctp *c, struct avct_pkt *b) __asm__("FUN_0821f868");
void avctp_closed(struct avctp *c, int arg) __asm__("FUN_0821f8a0");
void avctp_keyEvent(struct avctp *c, unsigned char label, unsigned short key) __asm__("FUN_0821f93c");
void avctp_kick(struct avctp *c) __asm__("FUN_0821f988");

int avctp_send(struct avctp *c, struct avct_pkt *b)
{
    if (c == 0)
        return 18;
    b->len = 0;
    b->f8 = c->label;
    return avct_send2(&c->ch, b);
}

void avctp_closed(struct avctp *c, int arg)
{
    struct avctp_ev ev;

    obex_linkClose(&c->link);
    obex_linkRemove(&c->link);
    ev.type = 3;
    ev.c = c;
    ev.u.arg = arg;
    c->cb(c, &ev);
}

void avctp_linkEvent(struct obex_link *l, unsigned char ev, int arg)
{
    struct avctp *c = (struct avctp *)((char *)l - 0x114);

    if (ev != 1)
        return;
    if (arg == 0 && avctp_open(c, 0) == 2)
        return;
    avctp_closed(c, l->f14);
}

void avctp_keyEvent(struct avctp *c, unsigned char label, unsigned short key)
{
    struct avctp_ev ev;

    ev.u.key = key & 0xff7f;
    ev.press = (key & 0x80) ? 0 : 1;
    ev.label = label;
    ev.type = 13;
    ev.c = c;
    c->cb(c, &ev);
    avctp_kick(c);
}
