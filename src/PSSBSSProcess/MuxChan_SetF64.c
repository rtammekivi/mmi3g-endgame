/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "muxchan.h"

void MuxChan_SetF64(struct MuxChan *c, int v) __asm__("FUN_0815d58e");

void MuxChan_SetF64(struct MuxChan *c, int v)
{
    if (v != c->f64)
        c->f64 = v;
}
