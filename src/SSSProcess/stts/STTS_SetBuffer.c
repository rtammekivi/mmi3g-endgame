/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int STTS_SetBuffer(void *handle, struct Stts *stts, void *buffer, int size)
{
    int ret = 0;

    if (handle == 0) {
        ret = 3;
    } else if (STTS_CheckHandle(handle, stts) != 0) {
        ret = 4;
    } else if (buffer == 0) {
        ret = 1;
    } else if (size == 0) {
        ret = 1;
    } else {
        stts->buffer = buffer;
        stts->bufferSize = size;
    }
    return ret;
}

