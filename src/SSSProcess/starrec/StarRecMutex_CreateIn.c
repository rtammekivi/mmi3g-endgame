/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

void *StarRecMutex_CreateIn(void *mem, int size)
{
    void *mutex;
    void *ret = 0;

    if (StarRec_PAL_MutexInitMemPtr(&mutex, mem, size) == 0)
        ret = mutex;
    return ret;
}
