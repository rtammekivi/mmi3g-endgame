/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopChunk_Lock(struct SaopChunk *chunk, short **samples, unsigned int **sizes, unsigned int **marks)
{
    int ret = 0;

    if (chunk == 0)
        ret = 3;
    else if (samples == 0 || *samples != 0 || sizes == 0 || *sizes != 0 || marks == 0 || *marks != 0)
        ret = 1;
    else if (chunk->samples == 0 || chunk->sizes == 0 || chunk->marks == 0 || chunk->state != 0)
        ret = 7;
    else {
        *samples = chunk->samples;
        *sizes = chunk->sizes;
        chunk->state = 1;
        *marks = chunk->marks;
    }
    return ret;
}
