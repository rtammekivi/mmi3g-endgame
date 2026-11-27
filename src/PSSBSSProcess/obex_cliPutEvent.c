/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexevt.h"

extern unsigned char obex_evRsp __asm__("d_083d5434");
extern unsigned short obex_evFc __asm__("d_083d5436");
extern unsigned short obex_evFa __asm__("d_083d5438");
extern unsigned short obex_evF14 __asm__("d_083d543a");
extern unsigned char obex_evOp __asm__("d_083d542d");

void obex_finish(struct obex *o, unsigned char status) __asm__("FUN_081e36f0");
int obex_chSendFinal(struct obex *o, unsigned char op, unsigned char kind) __asm__("FUN_081e4a64");

void obex_cliPutEvent(struct obex *o, unsigned char ev) __asm__("FUN_081e3908");

void obex_cliPutEvent(struct obex *o, unsigned char ev)
{
    unsigned char rsp;

    if (ev == 4) {
        obex_evOp = 2;
        rsp = o->ch.f21 & 0x7f;
        if (o->f2ac == 0x82) {
            if (rsp == 0x20)
                o->f2ae = 0;
            if (o->f2ae != 0) {
                o->f2af = rsp;
                return;
            }
            if (o->f2af != 0) {
                rsp = o->f2af;
                o->f2af = 0;
            }
        }
        if (rsp == 0x10 || rsp == 0x20) {
            if ((signed char)o->f2ad < 0) {
                if (o->f2ac != 0x20 && o->f2ac != 0x82) {
                    obex_evRsp = o->f2ac;
                    obex_finish(o, 4);
                } else
                    obex_finish(o, 3);
            } else if (o->f2ac != 0x20) {
                if (o->f2ac == 0x82) {
                    obex_evRsp = o->f2ac;
                    obex_finish(o, 4);
                } else if (o->f2ac == 0x81) {
                    o->f2ae++;
                    o->f2ad |= 0x80;
                    obex_chSendFinal(o, 0xff, 0);
                }
            } else {
                o->f2a2 = 0;
                obex_cliState = 8;
                o->f2a8(&obex_cliState);
            }
        } else {
            {
                char r = o->f2ac;
                if (r != (char)0x82) {
                    r = o->ch.f21 & 0x7f;
                    o->f2ac = r;
                }
                obex_evRsp = r;
            }
            obex_finish(o, 4);
        }
    } else if (ev == 1 || ev == 2) {
        obex_evRsp = o->ch.f23;
        obex_evFc = o->ch.fc;
        obex_evFa = o->ch.fa;
        obex_evt.f2c = o->ch.f4;
        obex_evF14 = o->ch.f14;
        obex_cliState = 5;
        o->f2a8(&obex_cliState);
    }
}
