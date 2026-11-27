/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_chAttach(struct obex_ch *c, struct obex_lower *l) __asm__("FUN_081e4b80");

int obex_attach(struct obex *o, struct obex_lower *l) __asm__("FUN_081e62bc");

int obex_attach(struct obex *o, struct obex_lower *l)
{
    return obex_chAttach(&o->ch, l);
}
