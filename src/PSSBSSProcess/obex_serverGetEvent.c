/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexevt.h"

void obex_serverReset(struct obex *o) __asm__("FUN_081e4d4c");
void obex_serverStore(struct obex *o) __asm__("FUN_081e5710");
void obex_notify(struct obex *o, unsigned char ev) __asm__("FUN_081e52f4");

void obex_serverGetEvent(struct obex *o, unsigned char ev) __asm__("FUN_081e5868");

void obex_serverGetEvent(struct obex *o, unsigned char ev)
{
    switch (ev) {
    case 3:
        if (o->f23c == 0)
            o->f235 = 0x90;
        obex_notify(o, 7);
        break;
    case 4:
        if ((signed char)o->ch.f22 < 0) {
            if (o->f220 == 0) {
                obex_btState = 12;
                o->f230(&obex_btState);
            }
        } else if (o->f220 != 0)
            o->ch.f22 |= 0x80;
        break;
    case 7:
        if ((signed char)o->ch.f22 >= 0)
            break;
        if (o->f220 == 0) {
            obex_serverReset(o);
            o->f235 = 0xc4;
            break;
        }
        if (o->f124 + o->f242 > 0)
            break;
        if (o->f224 == 0) {
            o->f22c = 0;
            o->f228 = 3;
            o->f220 = 0;
            if (o->f23c == 0)
                o->f235 = 0xa0;
        } else {
            o->f228 = (unsigned)o->f224 + 3 < obex_chLimit(&o->ch, o->ch.f22)
                ? o->f224 + 3 : obex_chLimit(&o->ch, o->ch.f22);
            if (o->f224 == -1)
                o->f228 = 0;
        }
        o->f236 = 11;
        break;
    case 1:
    case 2:
        if (o->ch.f23 == 'F')
            obex_serverStore(o);
        obex_notify(o, 5);
        break;
    }
}
