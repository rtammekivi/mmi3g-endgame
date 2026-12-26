/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_GetInfo(const void *data, struct GdmResInfo *const info)
{
    int ret = 0;

    if (info == 0) {
        ret = 6;
    } else if (data == 0) {
        GdmRes_memset(info, 0, sizeof(*info));
        info->minVersion.major = 5;
        info->minVersion.minor = 0;
        info->minVersion.patch = 4;
    } else {
        ret = GdmRes_ReadInfo(data, info);
        if (ret == 4)
            ret = 5;
    }
    return ret;
}
