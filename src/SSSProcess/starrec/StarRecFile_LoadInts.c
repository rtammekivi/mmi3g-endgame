/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int StarRecFile_LoadInts(int slot, struct StarRecHeader *header, void **data)
{
    if (header->type != 3 && header->type != 4)
        return 8;
    *data = internStarRec_PAL_malloc(header->count * 4);
    if (*data == 0)
        return 6;
    return StarRecFile_Read(slot, *data, 3, 4, read_ni4);
}
