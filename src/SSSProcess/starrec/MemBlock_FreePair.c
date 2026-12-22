/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

void MemBlock_FreePair(struct MemBlock **handle, void **extra)
{
    struct MemBlock *block = *handle;

    if (block != 0) {
        SIG_FREE(block->f16);
        SIG_FREE(block->f24);
        SIG_FREE(*handle);
    }
    if (extra != 0)
        SIG_FREE(*extra);
}
