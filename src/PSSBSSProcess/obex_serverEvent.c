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

int obex_attach(struct obex *o, struct obex_lower *l) __asm__("FUN_081e62bc");
int bt_chSendCtl(void *c, int on) __asm__("FUN_081f3e80");
void obex_linkDown(struct obex *o) __asm__("FUN_081e61b4");
void obex_sendData(struct obex *o, unsigned char *p, unsigned short n) __asm__("FUN_081e63b0");
int obex_l2Credit(void *l, unsigned char n) __asm__("FUN_081f4234");
void obex_disconnected(struct obex *o, unsigned char reason) __asm__("FUN_081e6208");
void obex_schedule(struct obex *o, void *buf) __asm__("FUN_081e6074");
void obex_poolPut(void *p) __asm__("FUN_081e6194");

void obex_serverEvent(void *ch, struct obex_chev *ev) __asm__("FUN_081e66b8");

void obex_serverEvent(void *ch, struct obex_chev *ev)
{
    struct obex_sreg *s;
    unsigned char *buf;

    obex_lock();
    s = (struct obex_sreg *)((char *)ch - 4);
    switch (ev->code) {
    case 1:
        if (obex_attach(s->r.f98, (struct obex_lower *)&s->r.f88) != 0) {
            bt_chSendCtl(ch, 1);
            s->r.state = 5;
        } else
            bt_chSendCtl(ch, 0);
        break;
    case 2:
        s->r.state = 6;
        s->r.fb2 = 0;
        s->r.f0 &= ~1;
        obex_linkDown(s->r.f98);
        break;
    case 5:
        s->r.fb2++;
        obex_sendData(s->r.f98, ev->data, ev->len);
        if (~s->r.f0 & 1) {
            obex_l2Credit(ch, s->r.fb2);
            s->r.fb2 = 0;
        }
        break;
    case 4:
        if (s->r.state > 1) {
            s->r.state = 1;
            obex_disconnected(s->r.f98, 0);
        }
        break;
    case 6:
        buf = ev->data;
        if (ev->f4 == 0)
            obex_schedule(s->r.f98, buf);
        else
            obex_poolPut(buf + 60);
        break;
    }
    obex_unlock();
}
