/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIP_FreeBuffers(short ***bufs, unsigned int cnt)
{
    int ret = 1;
    unsigned int i = 0;
    short **p;

    if (bufs == 0)
        ret = 4;
    else if (cnt == 0)
        ret = 4;
    else {
        p = *bufs;
        for (; i < cnt; i++) {
            if (p[i] != 0)
                internStarRec_PAL_free(p[i]);
        }
        internStarRec_PAL_free(*bufs);
        *bufs = 0;
    }
    return ret;
}
