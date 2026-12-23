typedef struct {
    short *state;
    short count, scale;
} Filter;

typedef struct {
    int *state;
    short count, scale;
} WideFilter;
#define CLIP(x) ((x) < -32768 ? -32768 : (x) > 32767 ? 32767 : (x))
static inline void scale_shift(short *dst, const short *src, int n, int round, short shift)
{
    int m = n;

    if (shift >= 0) {
        while (m > 0) {
            *dst++ = (*src++ + round) >> shift;
            m--;
        }
    } else {
        const short left = -shift;

        while (m > 0) {
            *dst++ = *src++ << left;
            m--;
        }
    }
}

void biquad_cascade(Filter *f, const short *c, short *x, const short scale, int n)
{
    int i, j;
    short shift;
    int round;

    if (c != 0 && n > 0) {
        const int count = *c++;

        if (count > 0 && count <= f->count) {
            short *s;

            shift = scale - f->scale;
            round = 0;
            s = f->state;
            if (shift != 0) {
                if (shift > 0)
                    round = 1 << (shift - 1);
                scale_shift(s, s, 4 * count, round, shift);
                f->scale = scale;
            }
            for (i = 0; i < count; i++) {
                int y;

                shift = *c++;
                round = 1 << (shift - 1);
                if (n == 1) {
                    y = (c[0] * x[0] + round) >> shift;
                    y += (c[1] * s[0] - c[3] * s[2] + round) >> shift;
                    y += (c[2] * s[1] - c[4] * s[3] + round) >> shift;
                    s[1] = s[0];
                    s[0] = x[0];
                    x[0] = CLIP(y);
                    s[3] = s[2];
                    s[2] = x[0];
                } else {
                    for (j = 0; j < 2; j++) {
                        y = (c[0] * x[j] + round) >> shift;
                        y += (c[1] * s[0] - c[3] * s[2] + round) >> shift;
                        y += (c[2] * s[1] - c[4] * s[3] + round) >> shift;
                        s[1] = s[0];
                        s[0] = x[j];
                        x[j] = CLIP(y);
                        s[3] = s[2];
                        s[2] = x[j];
                    }
                    for (; j < n; j++) {
                        y = (c[0] * x[j] + round) >> shift;
                        y += (c[1] * s[0] - c[3] * x[j - 1] + round) >> shift;
                        y += (c[2] * s[1] - c[4] * x[j - 2] + round) >> shift;
                        s[1] = s[0];
                        s[0] = x[j];
                        x[j] = CLIP(y);
                    }
                    s[3] = x[n - 2];
                    s[2] = x[n - 1];
                }
                s += 4;
                c += 5;
            }
        }
    }
}

void biquad_cascade_wide(WideFilter *f, const short *c, int *x, int n)
{
    int i, j;

    if (c != 0 && n > 0) {
        const short *p = c;
        const int count = *p++;

        if (count > 0 && count <= f->count) {
            int *s = f->state;

            for (i = 0; i < count; i++) {
                const int shift = *p++;
                const int round = 1 << (shift - 1);

                if (n == 1) {
                    int y = (p[0] * x[0] + round) >> shift;

                    y += (p[1] * s[0] - p[3] * s[2] + round) >> shift;
                    y += (p[2] * s[1] - p[4] * s[3] + round) >> shift;
                    s[1] = s[0];
                    s[0] = x[0];
                    x[0] = y;
                    s[3] = s[2];
                    s[2] = x[0];
                } else {
                    for (j = 0; j < 2; j++) {
                        int y = (p[0] * x[j] + round) >> shift;

                        y += (p[1] * s[0] - p[3] * s[2] + round) >> shift;
                        y += (p[2] * s[1] - p[4] * s[3] + round) >> shift;
                        s[1] = s[0];
                        s[0] = x[j];
                        x[j] = y;
                        s[3] = s[2];
                        s[2] = x[j];
                    }
                    for (; j < n; j++) {
                        int y = (p[0] * x[j] + round) >> shift;

                        y += (p[1] * s[0] - p[3] * x[j - 1] + round) >> shift;
                        y += (p[2] * s[1] - p[4] * x[j - 2] + round) >> shift;
                        s[1] = s[0];
                        s[0] = x[j];
                        x[j] = y;
                    }
                    s[3] = x[n - 2];
                    s[2] = x[n - 1];
                }
                s += 4;
                p += 5;
            }
        }
    }
}
