/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexreg.h"

int obex_clientUnregister(struct obex_creg *c) __asm__("FUN_081e64d0");

int obex_clientUnregister(struct obex_creg *c)
{
    if (c->r.state == 0)
        return 1;
    if (c->r.state != 1)
        return 0;
    if (obex_sinkUnregister(&c->r.f9c) != 0)
        return 0;
    c->r.state = 0;
    c->r.f98 = 0;
    return 1;
}
