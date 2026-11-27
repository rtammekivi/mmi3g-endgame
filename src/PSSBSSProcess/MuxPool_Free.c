/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "muxchan.h"

void MuxPool_Free(void *p) __asm__("FUN_0815d318");

void MuxPool_Free(void *p)
{
    void **h = (void **)p - 1;
    struct MuxPool *pool = *h;

    *h = pool->free;
    pool->free = h;
    pool->used--;
}
