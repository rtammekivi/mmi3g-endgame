/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_fits(struct obex *o, unsigned short n) __asm__("FUN_081e3dbc");

int obex_fits(struct obex *o, unsigned short n)
{
    int need = o->f124 + n;

    if (need > o->f14 || need > obex_chLimit(&o->ch, o->ch.f22))
        return 0;
    return 1;
}
