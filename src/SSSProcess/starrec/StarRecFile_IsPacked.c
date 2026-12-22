/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int StarRecFile_IsPacked(unsigned int type)
{
    int bit;

    if (type <= 18) {
        bit = 1 << type;
        if (bit & 0x7f200)
            return 1;
    }
    return 0;
}
