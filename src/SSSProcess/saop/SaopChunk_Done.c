/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopChunk_Done(struct SaopChunk *chunk)
{
    int ret = 0;

    if (chunk == 0)
        ret = 3;
    else if (chunk->samples == 0 || chunk->sizes == 0 || chunk->marks == 0 || chunk->state != 2)
        ret = 7;
    else {
        if (SaopDevice_CallDataCbs(chunk->dev, chunk->marks) != 0)
            ret = 7;
        StarRec_PAL_memset(chunk->samples, 0, chunk->channels * chunk->frames * 2);
        StarRec_PAL_memset(chunk->sizes, 0, chunk->channels * 4);
        StarRec_PAL_memset(chunk->marks, 0, chunk->channels * 4);
        chunk->state = 0;
        if (SaopDevice_CallEndCb(chunk->dev) != 0)
            ret = 7;
    }
    return ret;
}
