/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

void freeA2dpInstanceData(struct a2dp_stream *s) __asm__("FUN_081cab98");

int A2DP_GcfDeInit(struct a2dp **pm) __asm__("FUN_081cac78");

int A2DP_GcfDeInit(struct a2dp **pm)
{
    int ret = 0;
    struct a2dp *m;
    int i;

    if (pm == 0)
        return 1;
    m = *pm;
    if (m == 0) {
        ret = 1;
    } else {
        if (m->streams != 0)
            for (i = 0; i < m->stream_count; i++)
                freeA2dpInstanceData(&m->streams[i]);
        if (m->streams != 0) {
            internStarRec_PAL_free(m->streams);
            m->streams = 0;
        }
        if (m->instance != 0) {
            freeA2dpInstanceData(m->instance);
            internStarRec_PAL_free(m->instance);
            m->instance = 0;
        }
        if (m != 0)
            internStarRec_PAL_free(m);
        *pm = 0;
    }
    return ret;
}
