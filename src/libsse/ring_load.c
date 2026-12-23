#define MIN(a, b) ((a) < (b) ? (a) : (b))
#include "sse.h"
extern void biquad(void *, void *, float *, int);
static __inline__ void short_to_float(const short *in, float *out, int n)
{
    int i;

    for (i = 0; i < n; i++)
        out[i] = (float)in[i];
}

void ring_load(const short *in, int pos, int n, int step, int size, int fill, void *coef, void *state, float *ring)
{
    int i;
    int r, m, rest;
    int total = size + step;
    float *p;

    if (fill) {
        r = total;
        while (r > n) {
            if (r != total)
                StarRec_PAL_memcpy(ring + (total - r), ring, n * 4);
            else for (i = 0; i < n; i++)
                    ring[i] = (float)in[i];
            r -= n;
        }
        if (r != total)
            StarRec_PAL_memcpy(ring + (total - r), ring, r * 4);
        else for (i = 0; i < r; i++)
                ring[i] = (float)in[i];
        if (coef)
            biquad(state, coef, ring, total);
    }
    m = total - pos;
    if (m > n)
        m = n;
    rest = n - m;
    p = ring + pos;
    for (r = 0; r < m; r++)
        *p++ = (float)*in++;
    p = ring;
    for (; r < n; r++)
        *p++ = (float)*in++;
    if (coef) {
        biquad(state, coef, ring + pos, m);
        biquad(state, coef, ring, rest);
    }
}
