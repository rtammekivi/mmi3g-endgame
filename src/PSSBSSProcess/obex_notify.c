/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

struct obex_info {
    unsigned short f0;
    char pad2[2];
    int f4;
    int f8;
};

int obex_chMtu(struct obex_ch *c) __asm__("FUN_081ea03e");
extern unsigned char obex_btState __asm__("d_083d5444");
extern unsigned char obex_infoFlags __asm__("d_083d544c");
extern unsigned short obex_infoMtu __asm__("d_083d544e");
extern struct obex_info obex_info __asm__("d_083d5450");
extern unsigned short obex_infoF2 __asm__("d_083d5452");

int obex_notify(struct obex *o, unsigned char ev) __asm__("FUN_081e52f4");

int obex_notify(struct obex *o, unsigned char ev)
{
    if (o->f241 != 0) {
        o->f238 = 1;
        obex_btState = o->f241;
        o->f241 = 0;
        ((void (*)(unsigned char *))o->f230)(&obex_btState);
    }
    switch (ev) {
    case 5:
        switch (o->ch.f23 & 0xc0) {
        case 0:
        case 0x40:
            obex_infoMtu = o->ch.fc;
            { struct obex_info *i = &obex_info; __asm__ ("" : "+r" (i)); i->f4 = o->ch.f4;
            i->f0 = o->ch.fa; }
            obex_infoF2 = o->ch.f14;
            break;
        case 0xc0:
            obex_info.f8 = obex_chMtu(&o->ch);
            break;
        case 0x80:
            obex_info.f8 = o->ch.f0;
            break;
        }
        obex_infoFlags = o->ch.f23;
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        o->f241 = ev;
        ev = 0;
        break;
    }
    if (ev) {
        obex_btState = ev;
        ((void (*)(unsigned char *))o->f230)(&obex_btState);
    }
    return o->f22c == 0;
}
