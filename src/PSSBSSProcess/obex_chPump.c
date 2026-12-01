/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_xfer(struct obex *o, unsigned char op) __asm__("FUN_081e465c");
void *obex_poolGet(void) __asm__("FUN_081e604c");
void obex_serverFill(struct obex *o, unsigned char mode, unsigned char *p, int n) __asm__("FUN_081e5130");
void obex_bodyXfer(struct obex *o, unsigned char mode, unsigned char *p, int n) __asm__("FUN_081e3c14");
unsigned short obex_getF2a0(struct obex *o) __asm__("FUN_081e3d7a");
void obex_chClose(struct obex_ch *c) __asm__("FUN_081e426e");
void obex_chPump(struct obex *o) __asm__("FUN_081e48d8");

static __inline__ int obex_chAvail(struct obex *o, struct obex_ch *c)
{
    register signed char raw __asm__("r1") = *(signed char *)&c->f20;
    register unsigned int m __asm__("r5") = (unsigned char)raw;
    if (m == 0)
        return 0;
    else if (m > 9) {
        register unsigned int b __asm__("r1") = o->f242;
        register int w __asm__("r2") = *(short *)&o->f228;
        register int r __asm__("r0") = w;
        r += b;
        return r;
    } else
        return obex_getF2a0(o);
}

void obex_chPump(struct obex *o)
{
    struct obex_ch *c = &o->ch;
    int n;
    unsigned char *buf;
    int r;

    if (c->flags & 8) {
        c->flags &= ~8;
        { register unsigned char op __asm__("r5") = (c->flags & 1) ? c->f22 : c->f21; r = obex_xfer(o, op); }
        if (r != 2 && r != 0)
            obex_chClose(c);
        return;
    }
    if (c->f20 == 0)
        return;
    while ((n = (unsigned short)obex_chAvail(o, c)) != 0) {
        buf = obex_poolGet();
        if (buf == 0)
            break;
        __asm__ volatile ("" : : "r"(o)); if (c->lower->ops->f4(c->lower->ctx) < n)
            n = c->lower->ops->f4(c->lower->ctx);
        if (c->f20 > 9)
            obex_serverFill(o, c->f20, buf, n);
        else
            obex_bodyXfer(o, c->f20, buf, n);
        r = c->lower->ops->f8(c->lower->ctx, buf, n);
        if (r != 2 && r != 0) {
            obex_chClose(c);
            return;
        }
    }
    if (n == 0)
        c->f20 = n;
}
