/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int SttsIo_Create(void **buf, void **io, unsigned int size, unsigned int cap, int owned)
{
    int ret = 0;

    if (io == 0 || buf == 0 || size == 0 || cap > size) {
        ret = 1;
    } else {
        if (*buf == 0) {
            *buf = internStarRec_PAL_calloc(size, 1);
            if (*buf == 0)
                ret = 11;
        }
        if (ret == 0 && StarRec_IoMemInit(io, *buf, size, cap, 6, 2) != 0)
            ret = 1;
    }
    return ret;
}

