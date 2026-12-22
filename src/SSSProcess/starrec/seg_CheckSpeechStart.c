/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "segment.h"

void seg_CheckSpeechStart(struct Segmenter *seg)
{
    if (seg->speechFrames >= seg->minSpeech || (seg->maxSpeech > 0 && seg->speechFrames >= seg->maxSpeech)) {
        seg->current->speech = 1;
        seg->current->state = 2;
        seg->end = seg->start + seg->speechFrames;
        seg->current = seg_RingNext(seg->current, seg, 1);
        seg->state = 2;
        if (seg->maxSpeech > 0 && seg->speechFrames >= seg->maxSpeech)
            seg->tooLong = 1;
        seg_UpdateThreshold(seg);
    }
}
