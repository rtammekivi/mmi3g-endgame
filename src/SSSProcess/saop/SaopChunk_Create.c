/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopChunk_Create(struct SaopChunk **out, struct SaopDevice *dev, unsigned int channels, unsigned int frames)
{
    int ret = 0;
    struct SaopChunk *chunk = 0;

    if (out == 0 || *out != 0 || dev == 0 || channels == 0 || frames == 0)
        ret = 1;
    else {
        chunk = internStarRec_PAL_calloc(1, sizeof(*chunk));
        if (chunk == 0)
            ret = 2;
        else if ((chunk->samples = internStarRec_PAL_calloc(channels * frames, 2)) == 0)
            ret = 2;
        else if ((chunk->sizes = internStarRec_PAL_calloc(channels, 4)) == 0)
            ret = 2;
        else if ((chunk->marks = internStarRec_PAL_calloc(channels, 4)) == 0)
            ret = 2;
        else {
            chunk->dev = dev;
            chunk->channels = channels;
            chunk->frames = frames;
            chunk->state = 0;
            *out = chunk;
            chunk = 0;
        }
        if (chunk != 0)
            SaopChunk_Destroy(&chunk);
    }
    return ret;
}
