/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopDevice_GetBuffers(struct SaopDevice *dev, short **samples, unsigned int **sizes, unsigned int **marks)
{
    int ret = 0;

    if (dev == 0)
        ret = 3;
    else if (samples == 0 || *samples != 0 || sizes == 0 || *sizes != 0 || marks == 0 || *marks != 0)
        ret = 1;
    else if (dev->audioOut == 0 || dev->q.chunks == 0 || dev->q.chunks[dev->q.index] == 0 || SaopChunk_Lock(dev->q.chunks[dev->q.index], samples, sizes, marks) != 0)
        ret = 7;
    return ret;
}
