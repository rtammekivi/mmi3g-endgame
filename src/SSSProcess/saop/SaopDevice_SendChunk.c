/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopDevice_SendChunk(struct SaopDevice *dev)
{
    unsigned int index;
    struct SaopChunkMsg *msgs;
    int ret = 0;
    unsigned int max = 0;
    short *samples = 0;
    unsigned int *sizes = 0;
    unsigned int i;

    if (dev == 0)
        ret = 3;
    else if (dev->q.queue == 0 || dev->q.thread == 0 || dev->q.chunks == 0 || dev->q.chunks[dev->q.index] == 0 || SaopChunk_Queue(dev->q.chunks[dev->q.index], &samples, &sizes) != 0)
        ret = 7;
    else {
        for (i = 0; i < dev->channels; i++) {
            if (max < sizes[i])
                max = sizes[i];
        }
        max *= dev->channels;
        if (max == 0)
            ret = 7;
        else {
            index = dev->q.index;
            msgs = dev->q.msgs;
            msgs[index].type = 1;
            msgs[index].chunk = dev->q.chunks[index];
            if (MsgQueue_SendMsg(dev->q.queue, &msgs[index], 256) != 0)
                ret = 7;
            else if (dev->q.index < dev->q.count - 1)
                dev->q.index++;
            else
                dev->q.index = 0;
        }
    }
    return ret;
}
