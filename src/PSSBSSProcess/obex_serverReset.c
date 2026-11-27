/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

void obex_serverReset(struct obex *o) __asm__("FUN_081e4d4c");

void obex_serverReset(struct obex *o)
{
    o->f220 = 0;
    o->f22c = 0;
    o->f242 = 0;
    o->f241 = 0;
}
