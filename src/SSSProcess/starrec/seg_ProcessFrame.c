/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "segment.h"

void seg_ProcessFrame(struct SegFrame *frame, struct Segmenter *seg) __asm__("FUN_080b2a00");

void seg_ProcessFrame(struct SegFrame *frame, struct Segmenter *seg)
{
    struct SegFrame *current;
    int i;
    int num;

    if (seg->f124 == 1)
        return;
    if (frame == 0) {
        if (seg->state == 1) {
            current = seg->current;
            while ((unsigned int)seg->f168 > 1 && seg->f160 > seg->f164 && seg->state <= 1) {
                current->state = 1;
                seg->speechFrames++;
                seg->noiseEnergy += current->energy / 1024;
                seg->noiseCount++;
                seg_CheckSpeechStart(seg);
                seg->current = seg_RingNext(current, seg, 1);
                seg->f168--;
                seg->f164++;
                current = seg_RingNext(current, seg, 1);
            }
            current = seg->current;
            current->speech = 1;
            current->state = 2;
            seg->end = seg->start + seg->speechFrames;
            seg->current = seg_RingNext(current, seg, 1);
            seg->state = 2;
            seg_UpdateThreshold(seg);
        }
    } else {
        seg->f64++;
        if (seg->f64 > 0) {
            frame->speech = 0;
            frame->state = 3;
        }
        if (seg->state == 0) {
            if (frame->active == 0) {
                seg->read = frame;
                seg->current = frame;
                if (seg->f56[0] > 0 && seg->f64 >= seg->f56[0])
                    seg->f124 = 1;
            } else {
                seg_AddSpeechFrame(seg, frame);
                current = frame;
                seg->start = seg->f64 - seg->f108[1];
                if (seg->start <= 0)
                    seg->start = 1;
                for (i = seg->start; i < seg->f64; i++) {
                    current = seg_RingPrev(current, seg, 1);
                    current->state = 5;
                    seg->speechFrames++;
                }
                if (seg->f160 > 0) {
                    num = seg->f160;
                    if (num + seg->f108[1] + 16 > seg->nframes)
                        num = seg->nframes - seg->f108[1] - 16;
                    while (seg->start > 1 && num > 0) {
                        current = seg_RingPrev(current, seg, 1);
                        num--;
                        current->state = 1;
                        seg->speechFrames++;
                        seg->start--;
                    }
                }
                current->state = 4;
                seg->read = current;
                seg->state = 1;
            }
        } else if (seg->state == 1) {
            seg->f168++;
            if (frame->active == 0) {
                current = seg->current;
                if (seg->f160 > seg->f164) {
                    if ((unsigned int)seg->f168 > (unsigned int)seg->nframes >> 1) {
                        current->state = 1;
                        seg->speechFrames++;
                        seg->noiseEnergy += current->energy / 1024;
                        seg->noiseCount++;
                        seg_CheckSpeechStart(seg);
                        seg->current = seg_RingNext(current, seg, 1);
                        seg->f168--;
                        seg->f164++;
                    }
                } else {
                    current->speech = 1;
                    current->state = 2;
                    seg->end = seg->start + seg->speechFrames;
                    seg->current = seg_RingNext(current, seg, 1);
                    seg->f168--;
                    seg->state = 2;
                    seg_UpdateThreshold(seg);
                }
            } else if (frame->voice == 0) {
                if (seg->pauseFrames < seg->f108[2]) {
                    frame->state = 5;
                    seg->pauseFrames++;
                    seg->speechFrames++;
                    seg_CheckSpeechStart(seg);
                    if (seg->state <= 1)
                        seg->current = frame;
                    seg->f168 = 0;
                }
            } else {
                current = seg_RingPrev(frame, seg, 1);
                for (i = 0; i < seg->f108[1] && current->state == 3; i++) {
                    current->state = 5;
                    current = seg_RingPrev(current, seg, 1);
                }
                for (current = seg_RingNext(seg->current, seg, 1); current != frame;
                     current = seg_RingNext(current, seg, 1)) {
                    if (seg->state > 1)
                        break;
                    seg->speechFrames++;
                    seg_CheckSpeechStart(seg);
                    seg->current = seg_RingNext(current, seg, 1);
                    seg->f168--;
                }
                if (seg->state <= 1) {
                    seg_AddSpeechFrame(seg, frame);
                    seg->f168 = 0;
                }
            }
        }
    }
    seg->f44++;
    if ((unsigned int)seg->f44 >= (unsigned int)seg->nframes)
        seg->f44 = 0;
}
