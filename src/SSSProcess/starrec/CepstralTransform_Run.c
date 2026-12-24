/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct LevelTracker {
    int noise;
    int peak;
    int shortPos;
    int longPos;
    int max;
    int median;
    int count;
    int longHist[72];
    int shortHist[72];
    int longRing[37];
    int shortRing[17];
};

struct CepstralTransform {
    int size;
    int count;
    const int *coeffs;
    int divisor;
    struct LevelTracker *tracker;
};

int CepstralTransform_Run(struct CepstralTransform *transform, const int *in, int *out) __asm__("FUN_0810b230");

static inline int Max(int a, int b)
{
    return a > b ? a : b;
}

int CepstralTransform_Run(struct CepstralTransform *transform, const int *in, int *out)
{
    const int *coeff = transform->coeffs;
    int j;
    struct LevelTracker *tracker = transform->tracker;
    int median;
    int i;
    int pos;
    int old;
    int energy = in[0];
    int divisor;
    int count;
    int peak;
    int level;
    int left;
    int *longHist = tracker->longHist;
    int sum;
    int *shortHist = tracker->shortHist;
    int next;

    level = Max(0, (energy * 10 - 512) / 1024);
    if (level > 71)
        level = 71;
    pos = tracker->longPos;
    if (pos > 36)
        pos -= 37;
    tracker->longPos = pos + 1;
    old = tracker->longRing[pos];
    tracker->longRing[pos] = level;
    longHist[old]--;
    longHist[level]++;
    if (level >= tracker->max) {
        tracker->max = level;
    } else {
        level = tracker->max;
        if (longHist[level] <= 0) {
            do {
                level--;
            } while (longHist[level] <= 0);
            tracker->max = level;
        }
    }
    pos = tracker->shortPos;
    if (pos > 16)
        pos -= 17;
    tracker->shortPos = pos + 1;
    old = tracker->shortRing[pos];
    tracker->shortRing[pos] = level;
    shortHist[old]--;
    shortHist[level]++;
    median = tracker->median;
    count = tracker->count;
    if (median >= old && level > median) {
        count--;
        while (count <= 8)
            count += shortHist[++median];
    } else if (median >= level && old >= median && old != level) {
        const int *hist;

        count += old > median;
        hist = &shortHist[median];
        left = count - *hist;
        while (left > 8) {
            median--;
            hist--;
            count = left;
            left -= *hist;
        }
    }
    next = median + 1;
    tracker->median = median;
    tracker->count = count;
    peak = next;
    if (peak < tracker->noise)
        peak = tracker->noise;
    tracker->noise = peak;
    if (peak < tracker->peak)
        peak = tracker->peak;
    tracker->peak = peak;
    peak -= 12;
    if (next < peak)
        next = peak;
    out[0] = (energy - (next << 10) / 10) / 4;
    for (i = 1; i <= transform->count; i++) {
        const int *p = in + 1;

        divisor = transform->divisor;
        sum = 0;
        for (j = 0; j < transform->size; j++) {
            int c = *coeff++;
            int v = *p++;

            sum += v * c;
        }
        out[i] = sum / divisor / 4;
    }
    return 0;
}
