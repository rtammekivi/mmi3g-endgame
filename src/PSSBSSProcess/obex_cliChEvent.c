/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexevt.h"

struct obex_evg {
    char pad0[0x5d8];
    unsigned char cliState;
    char pad5d9[7];
    unsigned char rsp;
};

extern struct obex_evg obex_evg __asm__("d_083d4e54");
extern unsigned char obex_evOp __asm__("d_083d542d");
extern void (*const obex_cliStateTab[])(struct obex *o, unsigned char ev) __asm__("d_08386cc8");

unsigned int obex_chConnId(struct obex_ch *c) __asm__("FUN_081ea03e");
void obex_finish(struct obex *o, unsigned char status) __asm__("FUN_081e36f0");
void obex_chClose(struct obex_ch *c) __asm__("FUN_081e426e");

void obex_cliChEvent(struct obex *o, unsigned char ev) __asm__("FUN_081e372c");

void obex_cliChEvent(struct obex *o, unsigned char ev)
{
    struct obex_evg *g = &obex_evg;
    unsigned char *f;
    int c0, c8;

    obex_evt.cli = o;
    obex_evOp = o->ch.f22 & 0x7f;
    if (o->f2a4 == 0)
        return;
    switch (ev) {
    case 1:
        f = &o->ch.f23;
        c0 = (*f & 0xc0) == 0xc0;
        c8 = (*f & 0xc0) == 0x80;
        if (c8 | c0) {
            if (c0 > 0)
                obex_evt.f30 = obex_chConnId(&o->ch);
            if ((*f & 0xc0) == 0x80)
                obex_evt.f30 = o->ch.f0;
            g->rsp = *f;
            g->cliState = 5;
            o->f2a8(&g->cliState);
            return;
        }
        break;
    case 5:
        o->f2ae = 0;
        o->f2ac = 0x80;
        g->rsp = 0x80;
        obex_finish(o, 4);
        return;
    case 4:
        if ((signed char)o->ch.f21 >= 0) {
            obex_chClose(&o->ch);
            return;
        }
        o->f2ae--;
        break;
    }
    obex_cliStateTab[o->f2a4](o, ev);
}
