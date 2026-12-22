/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "segment.h"

void seg_SetF224(struct Segmenter *seg, int value)
{
    if (seg != 0)
        seg->f224 = value;
}
