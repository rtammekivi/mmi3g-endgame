/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "segment.h"

void seg_AddSpeechFrame(struct Segmenter *seg, struct SegFrame *frame)
{
    frame->state = 6;
    seg->pauseFrames = 0;
    seg->speechFrames++;
    seg->speechEnergy += frame->energy / 1024;
    seg->speechCount++;
    seg_CheckSpeechStart(seg);
    if (seg->state <= 1)
        seg->current = frame;
}
