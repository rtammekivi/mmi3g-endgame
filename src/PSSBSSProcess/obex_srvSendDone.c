/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_chSendFinal(struct obex *o, unsigned char op, unsigned char kind) __asm__("FUN_081e4a64");

void obex_srvSendDone(struct obex *o) __asm__("FUN_081e35d4");

void obex_srvSendDone(struct obex *o)
{
    unsigned char kind;

    obex_lock();
    if (o->f2ac != 0x82) {
        if (o->f2a4 == 2)
            o->f2ad = 2;
        else if (o->f2a4 == 3)
            o->f2ad = 3;
        else
            goto out;
        if (o->f124 != 0) {
            o->f2a0 = o->f124;
            o->f124 = 0;
            kind = 1;
            if (o->f2ad == 3 && o->f0c != 0)
                o->f2ad |= 0x80;
            o->f0c = 0;
        } else if (o->f2ad == 2) {
            if (o->f29c == 0) {
                o->f2a0 = 3;
                o->f2ad |= 0x80;
            } else {
                o->f2a0 = (unsigned int)o->f29c + 3 < obex_chLimit(&o->ch, 2) ? o->f29c + 3 : obex_chLimit(&o->ch, 2);
                if (o->f29c == -1)
                    o->f2a0 = 0;
            }
            kind = 2;
        } else {
            o->f2ad |= 0x80;
            kind = 0;
        }
        o->f2a2 = 0;
        o->f2ae++;
        obex_chSendFinal(o, o->f2ad, kind);
    }
out:
    obex_unlock();
}
