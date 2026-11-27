/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

unsigned short obex_getF2a0(struct obex *o) __asm__("FUN_081e3d7a");

unsigned short obex_getF2a0(struct obex *o)
{
    return o->f2a0;
}
