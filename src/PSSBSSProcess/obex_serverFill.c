/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void obex_serverReset(struct obex *o) __asm__("FUN_081e4d4c");

void obex_serverFill(struct obex *o, unsigned char op, unsigned char *dst, unsigned short max) __asm__("FUN_081e5130");

void obex_serverFill(struct obex *o, unsigned char op, unsigned char *dst, unsigned short max)
{
    int n;
    int r;

    if (op == 10) {
        if (o->f242 != 0) {
            n = (unsigned short)(max < o->f242 ? max : o->f242);
            bt_memcpy(dst, &o->f243[o->f22a], n);
            o->f22a += n;
            o->f242 -= n;
            if (o->f242 != 0)
                return;
            max -= n;
            o->f22a = 0;
            __asm__ volatile ("" : : "r" (max));
            dst += n;
        }
        max = max < o->f228 ? max : o->f228;
        bt_memcpy(dst, o->buf + o->f22a, max);
        o->f22a += max;
        o->f228 -= max;
        return;
    }
    if (o->f22a == 0) {
        if (o->ch.f21 == 0xa0)
            *dst++ = 0x49;
        else
            *dst++ = 0x48;
        *dst++ = o->f228 >> 8;
        *dst++ = o->f228;
        o->f228 -= 3;
        o->f22a += 3;
        max -= 3;
    }
    if (max != 0 && o->f220 != 0) {
        max = max < o->f228 ? max : o->f228;
        r = o->f8->f0(o->f220, dst, max);
        if (r != 32) {
            o->f235 = (unsigned char)r | 0x80;
            obex_serverReset(o);
        }
    }
    o->f228 -= max;
    o->f224 -= max;
}
