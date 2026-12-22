/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int StarRecNet_HasFlag(struct StarRecNet *net, int bit)
{
    return (net->f88 >> bit) & 1;
}
