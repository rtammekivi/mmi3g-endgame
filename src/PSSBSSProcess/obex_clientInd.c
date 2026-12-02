/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexreg.h"

struct obex_chev {
    unsigned char code;
    char pad1[3];
    int f4;
    unsigned short len;
    char padA[2];
    unsigned char *data;
};

int bt_l2Disconnect(void *ch) __asm__("FUN_081f3dbc");
void obex_linkDown(struct obex *o) __asm__("FUN_081e61b4");
int bt_chAccept(void *link, unsigned char srv, void *ch, unsigned char n) __asm__("FUN_081f3ca8");
int obex_clientRelease(struct obex_creg *c) __asm__("FUN_081e6870");
void obex_sendData(struct obex *o, unsigned char *p, unsigned short n) __asm__("FUN_081e63b0");
int obex_l2Credit(void *l, unsigned char n) __asm__("FUN_081f4234");
void obex_schedule(struct obex *o, void *buf) __asm__("FUN_081e6074");
void obex_poolPut(void *p) __asm__("FUN_081e6194");

void obex_clientInd(void *ch, struct obex_chev *ev) __asm__("FUN_081e68d8");

void obex_clientInd(void *ch, struct obex_chev *ev)
{
    struct obex_creg *c;
    unsigned char *buf;

    obex_lock();
    c = (struct obex_creg *)((char *)ch - 4);
    switch (ev->code) {
    case 2:
        if (c->r.state == 5) {
            c->r.state = 6;
            c->r.fb2 = 0;
            c->r.f0 &= ~1;
            obex_linkDown(c->r.f98);
        } else
            bt_l2Disconnect(ch);
        break;
    case 4:
        if (c->r.state == 5 && c->cur <= 1) {
            if (bt_chAccept((void *)c->fb4, c->chan[c->cur++], c->r.f4, 4) != 2)
                obex_clientRelease(c);
        } else if (c->r.state > 1)
            obex_clientRelease(c);
        break;
    case 5:
        c->r.fb2++;
        obex_sendData(c->r.f98, ev->data, ev->len);
        if (~c->r.f0 & 1) {
            obex_l2Credit(ch, c->r.fb2);
            c->r.fb2 = 0;
        }
        break;
    case 6:
        buf = ev->data;
        if (ev->f4 == 0)
            obex_schedule(c->r.f98, buf);
        else
            obex_poolPut(buf + 60);
        break;
    }
    obex_unlock();
}
