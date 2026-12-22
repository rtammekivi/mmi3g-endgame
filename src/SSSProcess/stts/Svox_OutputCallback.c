/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

void Svox_OutputCallback(void *engine, void *channel, void *data, int count, struct ChanCallback *callback)
{
    if (callback != 0 && callback->call != 0)
        callback->call(data, count * 2, callback->arg);
}

