/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexevt.h"

extern unsigned char obex_evRsp __asm__("d_083d5434");
extern unsigned short obex_evFc __asm__("d_083d5436");
extern unsigned short obex_evFa __asm__("d_083d5438");
extern unsigned short obex_evF14 __asm__("d_083d543a");

void obex_finish(struct obex *o, unsigned char status) __asm__("FUN_081e36f0");

void obex_chEvent(struct obex *o, unsigned char ev) __asm__("FUN_081e3868");

void obex_chEvent(struct obex *o, unsigned char ev)
{
    if (ev == 4) {
        if (o->ch.f21 == 0xa0)
            obex_finish(o, 3);
        else {
            o->f2ac = o->ch.f21 & 0x7f;
            obex_evRsp = o->f2ac;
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
