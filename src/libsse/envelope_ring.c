extern double sqrt(double x);
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
typedef struct {
    float level, floor;
    int valid;
} Entry;

typedef struct {
    char p0[4];
    short f4;
    char p6[6];
    float f12, f16, f20, f24, f28, f32, f36, f40;
    char p44[40];
    short f84, f86;
    char p88[4];
    short f92;
    char p94[78];
    Entry ring[15];
    short count, pos;
    int f356;
} State;

static inline float min(const float a, const float b)
{
    return a < b ? a : b;
}

static inline float max(const float a, const float b)
{
    return a > b ? a : b;
}

void envelope_ring(short a, short b, int hold, State *s)
{
    const short pos = s->pos, count = s->count;
    short i, prev;

    if (hold != 0 || b > 1500)
        for (i = 0; i < count; i++)
            s->ring[i].valid = 0;
    if (s->ring[pos].valid != 0) {
        float hi = s->f32 * s->f32, lo = s->f28 * s->f28;

        hi += (s->ring[pos].level * s->ring[pos].level - hi) * s->f36;
        lo += s->f36 * (s->ring[pos].floor * s->ring[pos].floor - lo);
        s->f32 = sqrt(MAX(hi, 0.0f));
        s->f28 = -(float)sqrt(MAX(lo, 1.0f));
        s->f84 = 0;
    } else if (s->f84 > s->f86) {
        if (s->f32 > 1e-10f)
            s->f32 -= s->f32 * s->f40;
        if (s->f28 > 0.0f ? s->f28 > 1e-10f : s->f28 < -1e-10f)
            s->f28 -= s->f28 * s->f40;
    } else if (s->f84 <= 9999 && s->f16 < 400.0f)
        s->f84 += s->f4;
    prev = pos > 0 ? pos - 1 : count - 1;
    s->f24 = MAX(s->f16, s->ring[prev].level);
    if (s->f24 > 0.0f) {
        const float v = s->f32;
        float x = 2.0f * v + v * 1500.0f / (v + 500.0f);

        x = MIN(x, 5000.0f);
        if (s->f24 > x)
            s->f24 = x;
    }
    {
        s->f20 = s->f12;
        if (s->f20 > -s->f24 / s->f92)
            s->f20 = -s->f24 / s->f92;
    }
    s->f356 = s->ring[pos].valid;
    s->ring[pos].level = s->f16;
    s->ring[pos].floor = s->f12;
    s->ring[pos].valid = hold == 0 && a > 150 && s->f16 > 400.0f && b < 600;
    if (pos < count - 1)
        s->pos = pos + 1;
    else
        s->pos = 0;
}
