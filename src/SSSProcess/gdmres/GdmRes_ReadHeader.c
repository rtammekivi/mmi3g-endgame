/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_ReadHeader(struct GdmRes *res, const void *data)
{
    struct GdmResStream stream;
    struct GdmResStream *s = &stream;
    int ret;
    int size;
    int value;

    ret = GdmResStream_Open(s, data, 0x47444420, 4);
    if (ret != 0) {
        res->error = ret;
        return ret;
    }
    ret = GdmResStream_ReadInfo(s, &res->info);
    if (ret != 0)
        return ret;
    if (res->info.runtimeVersion.major != res->info.minVersion.major ||
        res->info.runtimeVersion.minor > res->info.minVersion.minor) {
        res->error = 4;
        return 4;
    }
    size = GdmResStream_FindBlock(s, 0x43464720);
    if (size == 0)
        return 4;
    value = GdmResStream_ReadInt(s);
    if (value > 0)
        res->stackSize = value;
    else
        res->stackSize = 1024;
    res->f52[0] = GdmResStream_ReadInt(s);
    res->f52[1] = GdmResStream_ReadInt(s);
    res->f36[1] = GdmResStream_ReadInt(s);
    res->f36[0] = GdmResStream_ReadInt(s);
    res->f36[2] = GdmResStream_ReadInt(s);
    res->nevents = GdmResStream_ReadInt(s);
    res->f64 = GdmResStream_ReadInt(s);
    if (size > 35)
        res->startEvent = GdmResStream_ReadInt(s);
    else
        res->startEvent = -1;
    return 0;
}
