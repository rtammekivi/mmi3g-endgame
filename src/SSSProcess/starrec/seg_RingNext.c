/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "segment.h"

struct SegFrame *seg_RingNext(struct SegFrame *frame, struct Segmenter *seg, int n)
{
    struct SegFrame *last = &seg->frames[seg->nframes - 1];

    while (n != 0) {
        n--;
        if (frame == last)
            frame -= seg->nframes;
        frame++;
    }
    return frame;
}
