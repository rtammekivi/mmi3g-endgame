/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int StarRecFile_ReadInts(int slot, void *data)
{
    return StarRecFile_Read(slot, data, 3, 4, read_ni4);
}
