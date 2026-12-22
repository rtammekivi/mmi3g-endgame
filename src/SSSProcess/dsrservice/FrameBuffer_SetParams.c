/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int FrameBuffer_SetParams(struct FrameBuffer *buffer, void *owner, struct FrameParams *params)
{
    int ret = 0;

    if (buffer == 0) {
        ret = DSR_ERROR;
    } else {
        buffer->owner = owner;
        if (params != 0) {
            buffer->type = params->type;
            buffer->rate = params->rate;
            buffer->size = params->size;
        }
    }
    return ret;
}

