/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIP_AllocBuffers(unsigned int cnt, unsigned short size, short ***out, int channels)
{
    int ret = 1;
    short **bufs = 0;
    unsigned int i = 0;

    if (cnt == 0)
        ret = 4;
    else if (out == 0)
        ret = 4;
    else if (size == 0)
        ret = 4;
    else if (channels == 0)
        ret = 4;
    else {
        bufs = internStarRec_PAL_calloc(cnt, sizeof(*bufs));
        if (bufs == 0)
            ret = 2;
        else {
            for (i = 0; i < cnt && ret == 1; i++) {
                bufs[i] = internStarRec_PAL_calloc(size, sizeof(**bufs));
                if (bufs[i] == 0)
                    ret = 2;
            }
        }
        if (ret != 1) {
            if (SAIP_FreeBuffers(&bufs, cnt) != 1)
                bufs = 0;
        }
        *out = bufs;
    }
    return ret;
}
