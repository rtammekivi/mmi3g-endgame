/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int Rps_Alloc(struct Rps **handle)
{
    struct Rps *rps;
    char name[] = "RPS_Alloc";
    int ret;

    if (handle == 0)
        return -1;
    rps = internStarRec_PAL_calloc(1, sizeof(struct Rps));
    if (rps != 0)
        rps->buf = internStarRec_PAL_calloc(1, 513);
    if (rps != 0 && rps->buf != 0) {
        ret = 0;
        *handle = rps;
    } else {
        Rps_Free(&rps);
        ret = -5;
    }
    return ret;
}
