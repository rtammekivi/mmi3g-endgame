/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "segment.h"

void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n);
int seg_ClassifyFrame(struct Segmenter *seg, int *energy, int *values) __asm__("FUN_080b2e38");

static inline void seg_MarkBackward(struct Segmenter *seg, short index)
{
    if (seg->ringSize > 1) {
        int done = 0;
        short speech = 0;
        short i = index;
        short pause = 0;
        short hits = 0;
        short num = 0;

        do {
            i = seg_PrevIndex(seg, i);
            num++;
            if (seg->frames[i].f32[1] != 0) {
                done = 1;
            } else if (seg_CountLevels(seg, &seg->frames[i], &speech, &pause, seg->f202, &hits, seg->f212) != 0) {
                done = 1;
                seg->f108[1] = index - i;
                if (seg->f108[1] < 0)
                    seg->f108[1] += seg->ringSize;
                while (seg->frames[i].voiced == 0 && seg->frames[i].f32[0] == 0) {
                    seg->frames[i].level = 0x7fff;
                    if (seg->f186 == i)
                        break;
                    i = seg_NextIndex(seg, i);
                    seg->f108[1]--;
                }
            } else {
                seg->frames[i].level = seg->step * num;
                seg->frames[i].f32[1] = 1;
                if (seg->f184 == i) {
                    done = 1;
                    seg->f108[1] = index - i;
                    if (seg->f108[1] < 0)
                        seg->f108[1] += seg->ringSize;
                }
            }
        } while (done == 0);
    }
}

static inline void seg_MarkForward(struct Segmenter *seg, short index)
{
    if (seg->ringSize > 1) {
        int ok = 1;
        short i;

        if (seg->frames[index].minLevel > seg->minLevelLimit) {
            ok = 0;
        } else if (seg_CountLevels(seg, &seg->frames[index], &seg->f192, &seg->f194, seg->f204, &seg->f210,
                                   seg->f214) != 0) {
            i = index;
            ok = 0;
            while (seg->frames[i].voiced == 0 && seg->frames[i].f32[0] == 0) {
                seg->frames[i].minLevel = 0x7fff;
                if (seg->f184 == i)
                    break;
                i = seg_PrevIndex(seg, i);
                seg->f156++;
            }
        }
        if (ok != 0) {
            seg->frames[index].f32[1] = 1;
        } else {
            seg->frames[index].minLevel = 0x7fff;
            seg->frames[index].f32[1] = 0;
            seg->f210 = 0;
            seg->f192 = 0;
            seg->f194 = 0;
        }
    }
}

static inline void seg_UpdateLevels(struct Segmenter *seg, short index, int flag)
{
    struct SegFrame *frames = seg->frames;
    short *minLevel = &frames[index].minLevel;
    short *level = &frames[index].level;
    int *done = &frames[index].f32[1];
    short prev = frames[seg_PrevIndex(seg, index)].minLevel;

    if (flag != 0)
        seg->f206++;
    else
        seg->f206 = 0;
    if (seg->f172[2] == 0 && seg->f206 >= seg->f208) {
        *level = 0;
        *minLevel = 0;
        *done = 1;
        seg_MarkBackward(seg, index);
        seg->f192 = 0;
        seg->f194 = 0;
        seg->f210 = 0;
    } else {
        *level = 0x7fff;
        if (prev < 0x7fff - seg->step)
            *minLevel = prev + seg->step;
        else
            *minLevel = 0x7fff;
    }
    seg_MarkForward(seg, index);
}

static inline void seg_PushLevel(struct Segmenter *seg, int no, int *oldest, int *quiet)
{
    struct SegFrame *frame;
    short next;

    if (seg->f220 == 0)
        goto out;
    frame = &seg->frames[seg->f186];
    frame->f24 = no;
    frame->minLevel = 0x7fff;
    frame->level = 0x7fff;
    frame->voiced = seg->f172[1] != 0;
    frame->f32[0] = seg->f172[0];
    frame->f32[1] = 0;
    seg_UpdateLevels(seg, seg->f186, frame->f32[0]);
    if ((next = seg->f186 = seg_NextIndex(seg, seg->f186)) == seg->f184) {
        *oldest = seg->frames[next].f24;
        *quiet = seg_IsQuiet(seg, next);
        seg->f184 = seg_NextIndex(seg, next);
    }
    seg->f172[2] = 0;
out:
    return;
}

int seg_ClassifyFrame(struct Segmenter *seg, int *energy, int *values)
{
    struct SegFrame *frame = &seg->frames[seg->f44];
    int oldest = -1;
    int quiet;
    int limit;

    frame->energy = *energy;
    StarRec_PAL_memcpy(frame->values, values, seg->f4[0]);
    seg->f24++;
    if (seg->f224 == 1) {
        frame->active = frame->voice = 0;
        seg->noiseEnergy += frame->energy;
        seg->noiseCount++;
    } else if (seg->f224 == 2) {
        frame->active = frame->voice = 1;
        seg->f108[1] = 0;
    } else {
        if (seg->f172[1] == 0 && seg->state == 0) {
            seg->noiseEnergy += frame->energy;
            seg->noiseCount++;
        }
        seg_PushLevel(seg, seg->f64, &oldest, &quiet);
        if (seg_IsQuiet(seg, seg_PrevIndex(seg, seg->f186)) == 1) {
            frame->active = frame->voice = 1;
            seg->f156 = 0;
            seg->f104 = 1;
            seg->f100 = 0;
        } else {
            frame->voice = frame->active = 0;
            if (seg->state == 1) {
                if (seg->f88 != 0) {
                    if (seg->f104 != 0 && seg->f92 == 0) {
                        seg->f96 = 0;
                        seg->f100 = 1;
                    }
                    if (seg->f100 != 0 && seg->f96 < seg->f88) {
                        frame->active = frame->voice = 1;
                        seg->f156 = 0;
                        seg->f96++;
                    } else {
                        seg->f100 = 0;
                    }
                }
                seg->f104 = 0;
                if (frame->active == 0) {
                    seg->f156++;
                    limit = seg->wordPause;
                    if (seg->f84 != 0)
                        limit += seg->f80;
                    if (seg->f156 < limit)
                        frame->active = 1;
                }
            }
        }
    }
    return 0;
}
