/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "segment.h"

int seg_IsQuiet(struct Segmenter *seg, short index)
{
    int quiet = 0;

    if (seg->frames[index].minLevel < seg->minLevelLimit || seg->frames[index].level < seg->levelLimit)
        quiet = 1;
    return quiet;
}
