/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

struct Analysis {
    int hop;
    int size;
    int first;
    int pos;
    int fft;
    const float *window;
    float *state;
    float *work;
};

struct Feature {
    float *data;
    int shift;
};

void StarRec_PAL_FFT_Float(int fft, float *in, float *out, int size) __asm__("StarRec_PAL_FFTReal_Float");
void Srec_ComputeFeatures(struct Analysis *analysis, const short *samples, struct Feature *feature)
    __asm__("FUN_0810d29c");

static inline void Ring_Process(const short *samples, int size, const float *window, int first,
    int count, float *state, int pos, float *out)
{
    int start = pos;
    int total = size;
    int i;
    int j;
    int n;
    float *p;
    float *ring;

    if (first != 0) {
        i = total;
        while (i > count) {
            if (i != total) {
                StarRec_PAL_memcpy(state + (total - i), state, count * 4);
            } else {
                for (j = 0; j < count; j++)
                    state[j] = samples[j];
            }
            i -= count;
        }
        if (i != total) {
            StarRec_PAL_memcpy(state + (total - i), state, i * 4);
        } else {
            for (j = 0; j < i; j++)
                state[j] = samples[j];
        }
    }
    n = count;
    if (start + count >= total)
        n = total - start;
    ring = state + start;
    for (i = 0; i < n; i++)
        ring[i] = samples[i];
    for (i = n; i < count; i++)
        state[i - n] = samples[i];
    start = pos + count - 1;
    if (start >= total)
        start -= total;
    else if (start < 0)
        start += total;
    p = out + size;
    if (start < size) {
        n = start;
        for (i = 0; i <= n; i++)
            *p-- = window[i] * state[start--];
        if (start != 0) {
            i = n + 1;
            start = total - 1;
        } else {
            i = n + 1;
            start = total - 1;
        }
        for (; i < size; i++)
            *p-- = window[i] * state[start--];
    } else {
        for (i = 0; i < size; i++)
            *p-- = window[i] * state[start - i];
    }
    out[0] = out[size];
}

void Srec_ComputeFeatures(struct Analysis *analysis, const short *samples, struct Feature *feature)
{
    float *work = analysis->work;

    Ring_Process(samples, analysis->size, analysis->window, analysis->first,
        analysis->hop, analysis->state, analysis->pos, work);
    feature->shift = -IntLog2(analysis->size);
    StarRec_PAL_FFT_Float(analysis->fft, work, feature->data, analysis->size);
    feature->data[0] = 0.0f;
    feature->data[1] = 0.0f;
    analysis->pos += analysis->hop;
    if (analysis->pos >= analysis->size)
        analysis->pos -= analysis->size;
    analysis->first = 0;
}
