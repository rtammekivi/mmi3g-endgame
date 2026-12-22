/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopChunk_Destroy(struct SaopChunk **chunk)
{
    int ret = 0;

    if (chunk == 0 || *chunk == 0)
        ret = 3;
    else {
        if ((*chunk)->marks != 0) {
            internStarRec_PAL_free((*chunk)->marks);
            (*chunk)->marks = 0;
        }
        if ((*chunk)->sizes != 0) {
            internStarRec_PAL_free((*chunk)->sizes);
            (*chunk)->sizes = 0;
        }
        if ((*chunk)->samples != 0) {
            internStarRec_PAL_free((*chunk)->samples);
            (*chunk)->samples = 0;
        }
        internStarRec_PAL_free(*chunk);
        *chunk = 0;
    }
    return ret;
}
