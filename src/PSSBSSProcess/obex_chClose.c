/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

void obex_chClose(struct obex_ch *c) __asm__("FUN_081e426e");

void obex_chClose(struct obex_ch *c)
{
    c->f8 = 0;
    c->f20 = 0;
    c->f24 = 0;
    c->lower->ops->close(c->lower->ctx);
}
