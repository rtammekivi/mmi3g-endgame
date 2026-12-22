/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int StarRecCodes_Length(const short *codes)
{
    int n = 0;

    do {
        n++;
    } while (*codes++ >= 0);
    return n;
}
