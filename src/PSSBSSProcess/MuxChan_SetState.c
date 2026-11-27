/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "muxchan.h"

void MuxChan_SetState(struct MuxChan *c, unsigned char state) __asm__("FUN_0815d57c");

void MuxChan_SetState(struct MuxChan *c, unsigned char state)
{
    c->state = state;
}
