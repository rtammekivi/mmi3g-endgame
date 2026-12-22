/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int SttsIo_Free(void *io)
{
    _Bool ret = 0;
    void *buf = 0;

    if (io != 0) {
        if (StarRec_IoSeek(io, 0, 0) != 0 || StarRec_IoPtrGet(io, &buf) != 0)
            ret = 1;
        StarRec_IoMemClose(&io);
        if ((buf != 0) & !ret) {
            internStarRec_PAL_free(buf);
            buf = 0;
        }
    }
    return ret;
}

