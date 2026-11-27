/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

void freeAvrcpInstanceData(struct avrcp_stream *s) __asm__("FUN_081cd5d4");

int AVRCP_GcfDeInit(struct avrcp **pm) __asm__("FUN_081cd698");

int AVRCP_GcfDeInit(struct avrcp **pm)
{
    int ret = 0;
    struct avrcp *m = *pm;
    int i;

    if (m == 0) {
        ret = 1;
    } else {
        if (m->streams != 0)
            for (i = 0; i < m->stream_count; i++)
                freeAvrcpInstanceData(&m->streams[i]);
        if (m->streams != 0) {
            internStarRec_PAL_free(m->streams);
            m->streams = 0;
        }
        if (m->instance != 0) {
            freeAvrcpInstanceData((struct avrcp_stream *)m->instance);
            internStarRec_PAL_free(m->instance);
            m->instance = 0;
        }
        if (m != 0)
            internStarRec_PAL_free(m);
        *pm = 0;
    }
    return ret;
}
