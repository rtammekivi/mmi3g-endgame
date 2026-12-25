/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIPSrcData_Init(struct SAIPSrcData **out, int channelNo, int f24, void *cc)
{
    int ret = 1;
    struct SAIPSrcData *src;

    if (out == 0)
        ret = 4;
    else if (cc == 0)
        ret = 4;
    else {
        src = internStarRec_PAL_malloc(sizeof(*src));
        if (src == 0) {
            ret = 2;
        } else {
            src->f4 = 0;
            src->f8 = 0;
            src->next = 0;
            src->cc = 0;
            src->channelNo = channelNo;
            src->f24 = f24;
            src->f20 = 0;
        }
        *out = src;
    }
    return ret;
}
