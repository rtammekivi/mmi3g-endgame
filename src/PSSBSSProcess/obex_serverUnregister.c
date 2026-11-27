/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexreg.h"

int obex_uuidRelease(void *p) __asm__("FUN_081f392c");

int obex_serverUnregister(struct obex_sreg *s) __asm__("FUN_081e6610");

int obex_serverUnregister(struct obex_sreg *s)
{
    if (s->r.state == 0)
        return 1;
    if (s->r.state != 1)
        return 0;
    obex_uuidRelease(&s->fb4);
    if (obex_sinkUnregister(&s->r.f9c) != 0)
        return 0;
    s->r.state = 0;
    s->r.f98 = 0;
    return 1;
}
