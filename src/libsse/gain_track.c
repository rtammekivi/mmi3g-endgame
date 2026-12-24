#include "sse.h"
#include "level_math.h"

extern double sqrt(double);

#define ABS(x) ((x) > 0.0f ? (x) : -(x))
#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define TO_DB(v) do { \
    if ((v) > 0.001f) { \
        FloatBits u; \
        short n; \
        u.f = (v); \
        n = (short)(((u.s.hi & 0x7f80) >> 7) - 126); \
        u.s.hi = (u.s.hi & 0x807f) | 0x3f00; \
        (v) = (float)n * 301.03f - 808.53564f + (1228.801f - 422.2186f * u.f) * u.f; \
    } else \
        (v) = -3000.0f; \
} while (0)

void gain_track(Complex **rows, int channels, int size, int last, float floorMin, float devMin, int hold,
                float highMin, float highDevMax, float *floor0, float *level0, float *track0, float *floor1,
                float *level1, float *track1, int *count, float *dev, float *mean, float *devHigh, float *meanHigh,
                int *active, float *limit, float *work)
{
    float *mag[4];
    float low[4];
    float high[4];
    float inv = 1.0f / (float)channels;
    float inv1 = 1.0f / (float)(channels - 1);
    float s, sum, d, x, y, alpha, v;
    int i, j;

    last = last < 45 ? 45 : last;
    for (i = 0; i < channels; i++) {
        mag[i] = &work[i * size];
        s = 0.0f;
        for (j = 0; j <= 5; j++) {
            mag[i][j] = (float)sqrt(rows[i][j].re * rows[i][j].re + rows[i][j].im * rows[i][j].im);
            s += mag[i][j];
        }
        level0[i] += (s * (1.0f / 6.0f) - level0[i]) * 0.5f + 1.0e-15f;
    }
    sum = 0.0f;
    for (i = 0; i < channels; i++) {
        v = (level0[i] + 1.0f) / (floor0[i] + 1.0f);
        TO_DB(v);
        x = 0.02f * v;
        low[i] = x;
        sum += x;
    }
    *mean = sum * inv;
    s = 0.0f;
    for (i = 0; i < channels; i++) {
        d = low[i] - *mean;
        s += d * d;
    }
    *dev = (float)sqrt(s * inv1);
    if (*dev > devMin && floor0[0] > floorMin)
        *count = hold;
    for (i = 0; i < channels; i++) {
        s = 0.0f;
        for (j = 0; j <= 5; j++)
            s += ABS(rows[i][j].re) + ABS(rows[i][j].im);
        s *= 0.13083334f;
        alpha = s > track0[i] * 1.4f ? 0.01f : 0.1f;
        y = (s - track0[i]) * alpha + 1.0e-15f + track0[i];
        track0[i] = y;
        if (y > floor0[i])
            floor0[i] *= 1.002f;
        else
            floor0[i] = y;

        s = 0.0f;
        for (j = 19; j <= 45; j++)
            s += ABS(rows[i][j].re) + ABS(rows[i][j].im);
        s *= 0.029074074f;
        alpha = s > track1[i] * 1.4f ? 0.02f : 0.2f;
        y = (s - track1[i]) * alpha + 1.0e-15f + track1[i];
        track1[i] = y;
        if (y > floor1[i])
            floor1[i] *= 1.002f;
        else
            floor1[i] = y;
    }
    *active = 0;
    if (*count > 0) {
        (*count)--;
        for (i = 0; i < channels; i++) {
            for (j = 6; j <= last; j++)
                mag[i][j] = (float)sqrt(rows[i][j].re * rows[i][j].re + rows[i][j].im * rows[i][j].im);
        }
        for (j = 0; j <= last; j++) {
            limit[j] = mag[0][j];
            for (i = 1; i < channels; i++)
                limit[j] = MIN(mag[i][j], limit[j]);
        }
        sum = 0.0f;
        for (i = 0; i < channels; i++) {
            s = 0.0f;
            for (j = 19; j <= 45; j++)
                s += mag[i][j];
            y = level1[i];
            y += (s * (1.0f / 27.0f) - y) * 0.5f + 1.0e-15f;
            level1[i] = y;
            v = (y + 1.0f) / (floor1[i] + 1.0f);
            TO_DB(v);
            x = 0.02f * v;
            high[i] = x;
            sum += x;
        }
        *meanHigh = sum * inv;
        s = 0.0f;
        for (i = 0; i < channels; i++) {
            d = high[i] - *meanHigh;
            s += d * d;
        }
        *devHigh = (float)sqrt(s * (s * inv1));
        if (*meanHigh > highMin && highDevMax > *devHigh)
            *active = 1;
    } else {
        *meanHigh = 0.0f;
        *devHigh = 0.0f;
    }
}
