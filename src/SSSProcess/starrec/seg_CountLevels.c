/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "segment.h"

int seg_CountLevels(struct Segmenter *seg, struct SegFrame *frame, short *speech, short *pause, short maxSpeech,
                    short *hits, short maxHits)
{
    if (frame->voiced != 0) {
        *pause += seg->step;
        if (*pause > seg->pauseLimit)
            return 1;
        if (*speech >= seg->speechLimit)
            (*hits)++;
        *speech = 0;
    } else {
        *speech += seg->step;
        if (*speech > maxSpeech || (*hits >= maxHits && *speech >= seg->speechLimit))
            return 1;
        *pause = 0;
    }
    return 0;
}
