/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int StarRecFile_ReadText(int slot, void *data)
{
    return StarRecFile_Read(slot, data, 9, 9, read_ni1);
}
