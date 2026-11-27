/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexevt.h"

void obex_serverReset(struct obex *o) __asm__("FUN_081e4d4c");
void obex_serverStore(struct obex *o) __asm__("FUN_081e5710");
void obex_notify(struct obex *o, unsigned char ev) __asm__("FUN_081e52f4");

void obex_serverPutEvent(struct obex *o, unsigned char ev) __asm__("FUN_081e59e4");

void obex_serverPutEvent(struct obex *o, unsigned char ev)
{
    int r;
    unsigned short len;
    unsigned char *buf;

    switch (ev) {
    case 3:
        if (o->f23c == 0)
            o->f235 = 0x90;
        obex_notify(o, 6);
        break;
    case 4:
        if ((signed char)o->ch.f22 >= 0)
            break;
        if (o->f23c == 0)
            o->f235 = 0xa0;
        o->f22c = 0;
        if (o->f220 == 0) {
            obex_btState = 13;
            o->f230(&obex_btState);
        }
        o->f220 = 0;
        break;
    case 1:
    case 2:
        if (o->ch.f23 == 'H' || o->ch.f23 == 'I') {
            if (o->f220 == 0) {
                obex_btState = 12;
                o->f230(&obex_btState);
                if (o->f220 == 0) {
                    if (o->f235 == 0x90)
                        o->f235 = 0xc4;
                    obex_serverReset(o);
                    break;
                }
            }
            len = o->ch.f14;
            buf = (unsigned char *)o->ch.f4;
            if (len == 0)
                break;
            r = o->f8->f4(o->f220, buf, len);
            if (r != 32) {
                o->f235 = (unsigned char)r | 0x80;
                obex_serverReset(o);
            }
        } else {
            if (o->ch.f23 == 'F')
                obex_serverStore(o);
            obex_notify(o, 5);
        }
        break;
    }
}
