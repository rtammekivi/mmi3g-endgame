/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-optimize-sibling-calls */
#include "muxchan.h"

void MuxChan_FreeBuf(struct MuxBuf *b) __asm__("FUN_0815d5a8");

void MuxChan_FreeBuf(struct MuxBuf *b)
{
    MuxPool_Free(b);
}
