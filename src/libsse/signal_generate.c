typedef struct {
    unsigned state;
    int length, step, pos, on, count;
    short mode;
    short level;
    short row[4];
    void *filter, *history;
} Generator;

extern const float g_cos[] __asm__("d_0003d530");
extern void biquad_cascade(void *, void *, short *, int, int);
#define NOISE() ((short)(((seed = seed * 0x7ff8a3edu + 0x2aa01d31u) >> 16) - 32768))
static inline float sine(int phase)
{
    phase &= 511;
    if (phase < 256)
        return g_cos[phase];
    return -g_cos[phase - 256];
}

int signal_generate(Generator *g, int n, int period, short *out)
{
    int ret = 1;
    int i;

    switch (g->mode) {
    case 0:
        {
            unsigned seed = g->state;
            int count = g->count;

            for (i = 0; i < n; i++) {
                if (count < g->on) {
                    out[i] = NOISE();
                    out[i] = (out[i] * g->level) >> 15;
                } else {
                    out[i] = 0;
                }
                count++;
                if (count >= period)
                    count = 0;
            }
            g->state = seed;
            g->count = count;
            break;
        }
    case 1:
        {
            unsigned seed = g->state;
            int count = g->count;

            for (i = 0; i < n; i++) {
                out[i] = NOISE();
                out[i] = (out[i] * g->level) >> 15;
            }
            biquad_cascade(g->filter, g->history, out, 0, n);
            for (i = 0; i < n; i++) {
                if (count >= g->on)
                    out[i] = 0;
                count++;
                if (count >= period)
                    count = 0;
            }
            g->state = seed;
            g->count = count;
            break;
        }
    case 2:
        {
            unsigned seed = g->state;
            int count = g->count;
            int pos = g->pos;
            short *row = g->row;
            short white = 0;

            for (i = 0; i < n; i++) {
                if (!(pos & 1)) {
                    white = NOISE();
                    if ((pos & 3) == 0) {
                        row[0] = NOISE();
                        if ((pos & 7) == 0) {
                            row[1] = NOISE();
                            if ((pos & 15) == 0) {
                                row[2] = NOISE();
                                if ((pos & 31) == 0)
                                    row[3] = NOISE();
                            }
                        }
                    }
                }
                if (count < g->on) {
                    out[i] = NOISE();
                    out[i] = (out[i] + white + row[0] + row[1] + row[2] + row[3]) / 6;
                    out[i] = (out[i] * g->level) >> 15;
                } else {
                    out[i] = 0;
                }
                count++;
                pos++;
                if (count >= period)
                    count = 0;
            }
            g->state = seed;
            g->count = count;
            break;
        }
    case 3:
        {
            int count = g->count;

            for (i = 0; i < n; i++) {
                if (count < g->on) {
                    float x = sine((i + g->pos) * g->step);

                    out[i] = x * g->level;
                } else {
                    out[i] = 0;
                }
                count++;
                if (count >= period)
                    count = 0;
            }
            g->count = count;
            break;
        }
    case 4:
        {
            int count = g->count;
            int level = g->state;

            if (g->pos == 0) {
                level = g->level;
                count = 0;
            }
            for (i = 0; i < n; i++) {
                float x = sine((i + g->pos) * g->step);

                if (count < g->on)
                    out[i] = x * level;
                else
                    out[i] = 0;
                count++;
                if (count >= period) {
                    level = (level * 23198 + 16384) >> 15;
                    count = 0;
                    if (level < 2)
                        level = g->level;
                }
            }
            g->state = level;
            g->count = count;
            break;
        }
    case 5:
        {
            int count = g->count;
            int step = g->state;

            if (g->pos == 0) {
                step = g->step;
                count = 0;
            }
            for (i = 0; i < n; i++) {
                float x = sine((i + g->pos) * step);

                if (count < g->on)
                    out[i] = x * g->level;
                else
                    out[i] = 0;
                count++;
                if (count >= period) {
                    count = 0;
                    step += g->step;
                    if (step > 256)
                        step = g->step;
                }
            }
            g->state = step;
            g->count = count;
            break;
        }
    case 6:
        {
            int count = g->count;

            for (i = 0; i < n; i++) {
                if (count < g->on) {
                    if ((((g->pos + i) * g->step) & 511) < 256)
                        out[i] = g->level;
                    else
                        out[i] = -g->level;
                } else {
                    out[i] = 0;
                }
                count++;
                if (count >= period)
                    count = 0;
            }
            g->count = count;
            break;
        }
    case 7:
        {
            int count = g->count;

            for (i = 0; i < n; i++) {
                float x;
                int phase;

                if (count < g->on)
                    phase = ((i + g->pos) * g->step) & 511;
                else
                    phase = ((i + g->pos) * g->step + 256) & 511;
                x = phase < 256 ? g_cos[phase] : -g_cos[phase - 256];
                out[i] = x * g->level;
                count++;
                if (count >= 2 * g->on)
                    count = 0;
            }
            g->count = count;
            break;
        }
    }
    if (g->pos >= g->length)
        ret = 0;
    g->pos += n;
    return ret;
}
