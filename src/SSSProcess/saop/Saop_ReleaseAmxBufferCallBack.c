/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int Saop_ReleaseAmxBufferCallBack(void *buffer, struct SaopSampleSource *source)
{
    if (buffer == 0 || source == 0) {
    } else {
        source->release(source, buffer);
    }
}
