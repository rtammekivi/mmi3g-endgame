/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");

void obex_bodyXfer(struct obex *o, unsigned char mode, unsigned char *p, unsigned short n) __asm__("FUN_081e3c14");

void obex_bodyXfer(struct obex *o, unsigned char mode, unsigned char *p, unsigned short n)
{
    if (mode == 1) {
        if (o->f2a0 != 0) {
            n = n < o->f2a0 ? n : o->f2a0;
            bt_memcpy(p, o->buf + o->f2a2, n);
            o->f2a2 += n;
            o->f2a0 -= n;
        }
    } else {
        if (o->f2a2 == 0) {
            if ((signed char)o->ch.f22 < 0)
                *p = 0x49;
            else
                *p = 0x48;
            p[1] = o->f2a0 >> 8;
            p[2] = o->f2a0;
            p += 3;
            o->f2a0 -= 3;
            o->f2a2 += 3;
            n -= 3;
        }
        if (n != 0 && o->f2ac == 0x20) {
            n = n < o->f2a0 ? n : o->f2a0;
            if (o->f8->f0(o->f298, p, n) != 0x20 && o->f2ac != 0x82)
                o->f2ac = 0x81;
        }
        o->f29c -= n;
        o->f2a0 -= n;
    }
}
