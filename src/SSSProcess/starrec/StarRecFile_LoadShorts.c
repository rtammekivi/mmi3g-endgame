/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int StarRecFile_LoadShorts(int slot, struct StarRecHeader *header, void **data)
{
    if (header->type != 5 && header->type != 6)
        return 8;
    *data = internStarRec_PAL_malloc(header->count * 2);
    if (*data == 0)
        return 6;
    return StarRecFile_Read(slot, *data, 5, 6, read_ni2);
}
