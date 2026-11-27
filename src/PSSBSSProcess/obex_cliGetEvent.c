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
extern unsigned char obex_evRsp __asm__("d_083d5434");
extern unsigned short obex_evFc __asm__("d_083d5436");
extern unsigned short obex_evFa __asm__("d_083d5438");
extern unsigned short obex_evF14 __asm__("d_083d543a");
extern unsigned char obex_evOp __asm__("d_083d542d");

void obex_finish(struct obex *o, unsigned char status) __asm__("FUN_081e36f0");
int obex_chSendFinal(struct obex *o, unsigned char op, unsigned char kind) __asm__("FUN_081e4a64");

void obex_cliGetEvent(struct obex *o, unsigned char ev) __asm__("FUN_081e3a84");

void obex_cliGetEvent(struct obex *o, unsigned char ev)
{
    struct obex_evg *g;
    unsigned char rsp;
    unsigned char x;
    unsigned short n;
    unsigned char *f;
    unsigned char *p;

    switch (ev) {
    case 4:
        f = &o->ch.f21;
        g = &obex_evg;
        rsp = *f & 0x7f;
        obex_evOp = 3;
        if (rsp == 0x20)
            o->f2ae = 0;
        if (o->f2ac == 0x82 && o->f2ae != 0)
            return;
        if (rsp == 0x20) {
            if (o->f2ac == 0x20)
                obex_finish(o, 3);
            else {
                g->rsp = o->f2ac;
                obex_finish(o, 4);
            }
        } else if (rsp == 0x10) {
            if (o->f2ac == 0x20) {
                g->cliState = 8;
                o->f2a8(&g->cliState);
            } else if (o->f2ac == 0x82) {
                g->rsp = o->f2ac;
                obex_finish(o, 4);
            } else if (o->f2ac == 0x81) {
                o->f2ae++;
                obex_chSendFinal(o, 0xff, 0);
            }
        } else {
            if (o->f2ac == 0x82)
                g->rsp = o->f2ac;
            else {
                x = *f & 0x7f;
                o->f2ac = x;
                g->rsp = x;
            }
            obex_finish(o, 4);
        }
        break;
    case 1:
    case 2:
        if (o->ch.f23 == 0x48 || o->ch.f23 == 0x49) {
            n = o->ch.f14;
            p = (unsigned char *)o->ch.f4;
            if (n == 0)
                return;
            if (o->f2ac != 0x20)
                return;
            if (o->f8->f4(o->f298, p, n) == 0x20)
                return;
            if (o->f2ac != 0x82)
                o->f2ac = 0x81;
        } else {
            obex_evRsp = o->ch.f23;
            obex_evFc = o->ch.fc;
            obex_evFa = o->ch.fa;
            obex_evt.f2c = o->ch.f4;
            obex_evF14 = o->ch.f14;
            obex_cliState = 5;
            o->f2a8(&obex_cliState);
        }
        break;
    }
}
