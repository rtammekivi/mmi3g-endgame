extern double sqrt(double);
extern void vec_mag2_acc(float *, const float *, int);
extern void fill_one(float *, float, int);
extern void dft(float *, int, int, float *, int, int) __asm__("FUN_000266a8");

typedef struct {
    char pad0[64];

    struct {
        int f0;
        float *power, *corr, *root;
        float level;
        int phase, count, f28, bins, size;
    } state;
} Analyzer;

void periodogram_step(Analyzer *an, const float *const *const frames)
{
    int i;
    float peak;
    float *const corr = an->state.corr;
    float *const power = an->state.power;
    int phase = an->state.phase;
    const int n = an->state.bins;
    int count = an->state.count;
    const int size = an->state.size;

    for (i = 0; i < count; i++)
        if (i == phase)
            vec_mag2_acc(power, frames[phase], n);
    if (count == phase)
        dft(corr, 0, 1, power, n, size);
    switch (phase - count) {
    case 2:
        *corr *= 1.0f - 1.0f / (float)size * 0.0f;
        break;
    case 3:
        peak = *corr;
        if (peak > 0.0f) {
            float *const level = &an->state.level;

            *an->state.root = (float)sqrt(peak);
            *level = peak;
        } else {
            *an->state.root = 1.0f;
            an->state.level = 1.0f;
        }
        break;
    case 4:
        fill_one(power, 0.0f, n);
        break;
    }
    phase++;
    count += 4;
    if (phase > count)
        phase = 0;
    an->state.phase = phase;
}
