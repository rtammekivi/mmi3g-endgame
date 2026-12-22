/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopChunk_Queue(struct SaopChunk *chunk, short **samples, unsigned int **sizes)
{
    int ret = 0;

    if (chunk == 0)
        ret = 3;
    else if (samples == 0 || *samples != 0 || sizes == 0 || *sizes != 0)
        ret = 1;
    else if (chunk->samples == 0 || chunk->sizes == 0 || chunk->marks == 0 || chunk->state != 1)
        ret = 7;
    else {
        chunk->state = 2;
        *samples = chunk->samples;
        *sizes = chunk->sizes;
    }
    return ret;
}
