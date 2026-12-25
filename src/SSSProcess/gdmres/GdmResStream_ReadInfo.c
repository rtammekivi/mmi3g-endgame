/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmResStream_ReadInfo(struct GdmResStream *stream, struct GdmResInfo *info)
{
    int i;

    if (GdmResStream_FindBlock(stream, 0x56455220) == 0)
        return 4;
    for (i = 0; i < 5; i++)
        info->name[i] = GdmResStream_ReadByte(stream);
    info->name[5] = 0;
    info->fileVersion.major = GdmResStream_ReadByte(stream);
    info->fileVersion.minor = GdmResStream_ReadByte(stream);
    info->fileVersion.patch = GdmResStream_ReadByte(stream);
    info->flags = GdmResStream_ReadByte(stream);
    info->runtimeVersion.major = GdmResStream_ReadByte(stream);
    info->runtimeVersion.minor = GdmResStream_ReadByte(stream);
    info->runtimeVersion.patch = GdmResStream_ReadByte(stream);
    info->minVersion.major = 5;
    info->minVersion.minor = 0;
    info->minVersion.patch = 4;
    info->f16[0] = GdmResStream_ReadByte(stream);
    info->f16[1] = GdmResStream_ReadByte(stream);
    for (i = 0; i < 6; i++)
        info->f18[i] = GdmResStream_ReadByte(stream);
    return 0;
}
