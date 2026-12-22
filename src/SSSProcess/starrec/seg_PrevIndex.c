/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "segment.h"

short seg_PrevIndex(struct Segmenter *seg, short index)
{
    if (index > 0)
        return index - 1;
    return seg->ringSize - 1;
}
