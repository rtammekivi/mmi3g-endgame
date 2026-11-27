/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

void obex_resetF124(struct obex *o) __asm__("FUN_081e3d90");

void obex_resetF124(struct obex *o)
{
    obex_lock();
    o->f124 = 0;
    obex_unlock();
}
