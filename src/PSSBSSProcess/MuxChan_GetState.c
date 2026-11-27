/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "muxchan.h"

unsigned char MuxChan_GetState(struct MuxChan *c) __asm__("FUN_0815d562");

unsigned char MuxChan_GetState(struct MuxChan *c)
{
    if (c == 0)
        return 0;
    return c->state;
}
