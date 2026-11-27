/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexreg.h"

struct obex_desc {
    unsigned short f0;
    unsigned short f2;
    unsigned char *f4;
};

int obex_serverDesc(struct obex_sreg *s, struct obex_desc *d, unsigned char want) __asm__("FUN_081e666c");

int obex_serverDesc(struct obex_sreg *s, struct obex_desc *d, unsigned char want)
{
    obex_lock();
    if (want) {
        d->f0 = 4;
        d->f2 = 19;
        d->f4 = s->fb5;
    }
    obex_unlock();
    return 1;
}
