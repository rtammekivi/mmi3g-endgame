/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "rpsstate.h"

extern const int rps_center[] __asm__("d_0817cebc");
extern const int rps_low[] __asm__("d_0817cf08");
extern const int rps_high[] __asm__("d_0817ce70");

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

float ExpFloat(float x) __asm__("FUN_0810e800");

int Feat_Init(struct RpsState *state, float warp)
{
    struct RpsWork *work = state->work;
    float diff = warp - work->f24;

    if (diff * diff > 1.0e-4f) {
        int order = state->order;
        float *center = work->f44;
        float *low = work->f36;
        float *high = work->f40;
        int half = work->half;
        int *first = state->f12;
        int *num = state->f16;
        float *left = work->f4;
        float *right = work->f8;
        float *window = work->window;
        float *out = state->buffer;
        int from;
        int to;
        int i;
        int j;

        work->f24 = warp;
        for (j = 0; j < state->size / 2; j++)
            window[j] = 0.0f;
        for (i = 0; i < 3; i++) {
            const int *table;
            float *dst;

            switch (i) {
            case 0:
                table = rps_low;
                dst = low;
                break;
            case 2:
                table = rps_high;
                dst = high;
                break;
            case 1:
                table = rps_center;
                dst = center;
                break;
            default:
                table = rps_center;
                dst = center;
                break;
            }
            for (j = 0; j < order; j++) {
                float lower = state->work->step;
                float upper = state->work->length;
                float value = table[j];

                if (value > upper) {
                    dst[j] = value;
                } else {
                    float range = upper - lower * warp;
                    float below = MIN(value, lower) * warp;
                    float over = value - lower;
                    float above = 0.0f;

                    if (!(above > over))
                        above = over;
                    dst[j] = below + above * range / (upper - lower);
                }
            }
        }
        for (j = 0; j < order - 1; j++) {
            right[j] = high[j] * 4.0f - 2.0f * (center[j + 1] - high[j]);
            left[j + 1] = low[j + 1] * 4.0f + 2.0f * (low[j + 1] - center[j]);
        }
        left[0] = center[0] * 16.0f * center[0] / right[0];
        right[order - 1] = center[order - 1] * 16.0f * center[order - 1] / left[order - 1];
        for (i = 0; i < order; i++) {
            int nbuffers = state->work->nbuffers;
            float size = state->size;
            float rate = state->rate;
            int last;

            from = (int)(low[i] * size / rate) + 1 - nbuffers;
            last = (int)(high[i] * size / rate) + nbuffers;
            from = MAX(from, 0);
            to = half;
            if (half > last)
                to = last;
            first[i] = from;
            num[i] = to - from + 1;
            for (j = from; j <= to; j++) {
                float freq = (float)(j * 4) * rate / size;
                float lower = left[i];
                float upper = right[i];
                float rise = lower - low[i] * 4.0f;
                float fall = high[i] * 4.0f - upper;
                float value;

                if (freq < lower)
                    value = ExpFloat((freq - lower) * 0.921034f / rise);
                else if (freq > upper)
                    value = ExpFloat((upper - freq) * 0.921034f / fall);
                else
                    value = 1.0f;
                *out++ = value;
                window[j] += value;
            }
        }
        if (state->work->f20) {
            from = 0;
            while (window[from] < 1.0f)
                window[from++] = 1.0f;
            to = half;
            while (window[to] < 1.0f)
                window[to--] = 1.0f;
            for (; from <= to; from++)
                window[from] = 1.0f / window[from];
        }
        out = state->buffer;
        for (i = 0; i < order; i++) {
            for (j = first[i]; j < first[i] + num[i]; j++) {
                if (state->work->f20)
                    *out *= window[j];
                out++;
            }
        }
    }
    return 0;
}
