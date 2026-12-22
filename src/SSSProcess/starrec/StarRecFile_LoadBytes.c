/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int StarRecFile_LoadBytes(int slot, struct StarRecHeader *header, void **data)
{
    if (header->type != 7 && header->type != 8)
        return 8;
    *data = internStarRec_PAL_malloc(header->count);
    if (*data == 0)
        return 6;
    return StarRecFile_Read(slot, *data, 7, 8, read_ni1);
}
