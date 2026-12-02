/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexreg.h"
#include "obexlink.h"

void obex_clientEvent(void) __asm__("FUN_081e6a1c");
void obex_clientInd(void) __asm__("FUN_081e68d8");

int obex_clientRegister(struct obex_creg *c) __asm__("FUN_081e6400");

static inline void dlz(struct dl *d)
{
    d->prev = 0;
    d->next = 0;
}

int obex_clientRegister(struct obex_creg *c)
{
    struct obex *o = (struct obex *)((char *)c - 0x158);
    int ret;

    bt_memset(c, 0, sizeof(*c));
    c->r.f88 = obex_regDesc;
    c->r.f8c = c->r.f4;
    c->r.f94 = 4;
    c->r.f98 = o;
    dlz((struct dl *)&c->fb8);
    c->r.f90 = &c->r.state;
    c->fb4 = 0;
    c->fc0 = obex_clientEvent;
    c->r.fa0 = 0;
    c->r.f9c = 0;
    c->r.fa4 = obex_clientEvent;
    if ((ret = obex_sinkRegister(&c->r.f9c)) == 0) {
        c->fe0 = obex_clientEvent;
        c->r.f0c = obex_clientInd;
        c->r.f10 = 0x29b;
        c->r.f12 = 0;
        c->r.state = 1;
        if (obex_regReady() == 1) {
            ret = obex_regPublish(&c->r.fac);
            if (ret != 0)
                return ret;
        }
        ret = 0;
    }
    return ret;
}
