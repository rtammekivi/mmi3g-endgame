#include "sse.h"

typedef struct {
    void *coef;
    void *state;
    short *buf;
    short maxIn;
    short maxOut;
    short up;
    short down;
    short zeroStuff;
} Resampler;

extern void biquad_cascade(void *coef, void *state, short *buf, int mode, int n);

void resample(const Resampler *const s, const short *const in, const int n, short *const out)
{
    int i, k, v, count, total;
    const int up = s->up, down = s->down;
    int j = 0;

    if (n < 0) {
        count = s->maxIn;
        total = s->maxOut;
    } else {
        count = n;
        total = n * up / down;
        if (total > s->maxOut) {
            total = s->maxOut;
            count = s->maxIn;
        }
    }
    if (up > 1) {
        if (s->zeroStuff != 0) {
            StarRec_PAL_memset(s->buf, 0, up * count * 2);
            for (i = 0; i < count; i++) {
                s->buf[j] = in[i];
                j += up;
            }
        } else {
            for (i = 0; i < count; i++) {
                const short x = in[i];

                for (k = 0; k < up; k++)
                    s->buf[j + k] = x;
                j += up;
            }
        }
    } else
        StarRec_PAL_memcpy(s->buf, in, count * 2);
    biquad_cascade(s->coef, s->state, s->buf, 0, total * down);
    if (s->zeroStuff != 0 && up > 1) {
        for (i = 0, j = 0; i < total; i++) {
            v = up * s->buf[j];
            out[i] = v < -32768 ? -32768 : v > 32767 ? 32767 : v;
            j += down;
        }
    } else if (down > 1) {
        for (i = 0, j = 0; i < total; i++) {
            out[i] = s->buf[j];
            j += down;
        }
    } else
        StarRec_PAL_memcpy(out, s->buf, total * 2);
}
