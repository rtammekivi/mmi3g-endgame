/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

extern unsigned char obex_srvInfo __asm__("d_083d544c");

void obex_serverStore(struct obex *o) __asm__("FUN_081e5710");
void obex_notify(struct obex *o, unsigned char ev) __asm__("FUN_081e52f4");

void obex_serverChEvent(struct obex *o, unsigned char ev) __asm__("FUN_081e5b14");

void obex_serverChEvent(struct obex *o, unsigned char ev)
{
    unsigned char code = 0;

    switch (ev) {
    case 3:
        if ((signed char)o->ch.f22 >= 0) {
            o->f235 = 0xc0;
            o->f22c = 0;
            break;
        }
        switch (o->ch.f22) {
        case 0x80:
            code = 9;
            break;
        case 0x81:
            code = 10;
            break;
        case 0x85:
            code = 8;
            obex_srvInfo = o->ch.f29;
            break;
        case 0xff:
            code = 11;
            break;
        }
        if (code != 0)
            obex_notify(o, code);
        break;
    case 4:
        o->f22c = 0;
        break;
    case 1:
    case 2:
        if (o->ch.f23 == 'F')
            obex_serverStore(o);
        obex_notify(o, 5);
        break;
    }
}
