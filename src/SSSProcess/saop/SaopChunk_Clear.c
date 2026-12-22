/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopChunk_Clear(struct SaopChunk *chunk)
{
    int ret = 0;

    if (chunk == 0)
        ret = 3;
    else if (chunk->state == 0)
        ret = 7;
    else {
        StarRec_PAL_memset(chunk->samples, 0, chunk->channels * chunk->frames * 2);
        StarRec_PAL_memset(chunk->sizes, 0, chunk->channels * 4);
        StarRec_PAL_memset(chunk->marks, 0, chunk->channels * 4);
        chunk->state = 0;
    }
    return ret;
}
