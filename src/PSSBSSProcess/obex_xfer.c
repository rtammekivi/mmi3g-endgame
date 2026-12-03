/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_xfer(struct obex *o, unsigned char op) __asm__("FUN_081e465c");
void *obex_poolGet(void) __asm__("FUN_081e604c");
void be16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
unsigned short obex_getF2a0(struct obex *o) __asm__("FUN_081e3d7a");
unsigned short obex_serverBody(struct obex *o, unsigned char *p, unsigned short n) __asm__("FUN_081e5278");
unsigned short obex_putBody(struct obex *o, unsigned char *p, unsigned short n) __asm__("FUN_081e3d0c");
void obex_serverFill(struct obex *o, unsigned char op, unsigned char *dst, unsigned short max) __asm__("FUN_081e5130");
void obex_bodyXfer(struct obex *o, unsigned char mode, unsigned char *p, unsigned short n) __asm__("FUN_081e3c14");
void obex_chPump(struct obex *o) __asm__("FUN_081e48d8");

#define obex_avail(o, c, st) (((st) = (c)->f20) == 0 ? 0 : (st) > 9 ? (o)->f228 + (o)->f242 : obex_getF2a0(o))

int obex_xfer(struct obex *self, unsigned char op)
{
    struct obex *o = self;
    struct obex_ch *c = &o->ch;
    unsigned char *mode = &c->f22;
    unsigned char *buf;
    unsigned short n;
    unsigned short m, len;
    unsigned short hl;
    int k;
    unsigned char st;
    int ret;

    buf = obex_poolGet();
    if (buf == 0) {
        c->flags |= 8;
        return 2;
    }
    n = ((unsigned short (*)(void *))c->lower->ops->f4)(c->lower->ctx);
    k = *mode & 0x7f;
    if (k == 0) {
        m = n << 2;
        m = m < 0xff ? 0xff : m;
        {
            register int v __asm__("r1") = 0x10;
            buf[3] = v;
        }
        buf[4] = k;
        hl = 7;
        be16_put(buf + 5, m);
    } else {
        hl = 3;
        if (c->flags & 1)
            if (k == 5) {
                buf[3] = c->f29;
                buf[4] = 0;
                hl = 5;
            }
    }
    if ((st = c->f20) == 0)
        n = hl;
    else if ((st > 9 ? o->f228 + o->f242 : obex_getF2a0(o)) == 0) {
        if (c->flags & 4)
            n = c->fe < n ? c->fe : n;
        else
            n = n > 0xff ? 0xff : n;
        if (c->f20 > 9)
            n = hl + obex_serverBody(o, buf + hl, n - hl);
        else
            n = hl + obex_putBody(o, buf + hl, n - hl);
    } else {
        len = hl + obex_avail(o, c, st);
        n = n < len ? n : len;
        if ((st = c->f20) > 9)
            obex_serverFill(o, st, buf + hl, n - hl);
        else
            obex_bodyXfer(o, st, buf + hl, n - hl);
        goto send;
    }
    len = n;
send:
    if ((o->f2b0 != 0) & (op == 2) && o->f29c == 0) {
        o->f2ad |= 0x80;
        op = o->f2ad;
        buf[3] = 0x49;
    }
    buf[0] = op;
    buf[1] = len >> 8;
    buf[2] = len;
    ret = c->lower->ops->f8(c->lower->ctx, buf, n);
    if (obex_avail(o, c, st) > 0) {
        obex_chPump(self);
        __asm__ volatile ("" : : "r" (buf));
    } else {
        c->f20 = 0;
        __asm__ volatile ("" : : "r" (buf));
    }
    return ret;
}
