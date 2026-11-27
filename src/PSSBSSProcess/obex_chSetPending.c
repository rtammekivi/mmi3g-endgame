/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "obex.h"

void obex_chSetPending(struct obex_ch *c) __asm__("FUN_081e4a88");

void obex_chSetPending(struct obex_ch *c)
{
    c->f2c = 1;
}
