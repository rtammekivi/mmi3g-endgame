/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int MemBlock_Free(void **handle)
{
    if (*handle == 0)
        return 0;
    SIG_FREE(*handle);
    return 0;
}
