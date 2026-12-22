/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

unsigned short PNet_GetBit(int bit)
{
    return 1 << bit;
}
