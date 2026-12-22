/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int MemBlock_FreeAll(struct MemBlock **handle)
{
    struct MemBlock *block;

    if (handle != 0 && (block = *handle) != 0) {
        SIG_FREE(block->f4);
        SIG_FREE(block->f8);
        SIG_FREE(block->f12);
        SIG_FREE(block->f16);
        SIG_FREE(*handle);
    }
    return 0;
}
