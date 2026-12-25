/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "segment.h"

int seg_ResetUtterance(struct Segmenter *seg)
{
    int i;
    int z = 0;

    seg->read = seg->frames;
    seg->current = seg->frames;
    seg->f184 = z;
    seg->f186 = z;
    seg->f64 = z;
    seg->start = z;
    seg->end = z;
    seg->f168 = z;
    seg->f164 = z;
    seg->f84 = z;
    seg->f92 = z;
    seg->tooLong = z;
    seg->f124 = z;
    seg->f156 = z;
    seg->speechCount = z;
    seg->noiseCount = z;
    seg->speechEnergy = z;
    seg->noiseEnergy = z;
    seg->f96 = z;
    seg->f100 = z;
    seg->f104 = z;
    seg->state = z;
    seg->speechFrames = z;
    seg->pauseFrames = z;
    seg->f32 = z;
    seg->f24 = z;
    seg->f206 = z;
    for (i = 0; i < seg->ringSize; i++) {
        seg->frames[i].minLevel = 0x7fff;
        seg->frames[i].level = 0x7fff;
    }
    seg->f192 = 0;
    seg->f194 = 0;
    seg->f210 = 0;
    return 0;
}
