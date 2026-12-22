/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_ReadInfo(const void *data, struct GdmResInfo *info)
{
    struct GdmResStream stream;
    int ret = GdmResStream_Open(&stream, data, 0x47444420, 4);

    if (ret == 0)
        ret = GdmResStream_ReadInfo(&stream, info);
    return ret;
}
