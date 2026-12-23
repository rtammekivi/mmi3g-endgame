typedef struct {
    char pad0[120];
    float ratio;
    float floorRatio;
} CouplingParams;

void coupling_track(const float *const ref, const float *const scale, const float *const peak, const float *noise,
    const float corr, const float down, const float up, const float *echo, const float *power, const float *floor,
    float *coupling, float *mean, int *count, const int *index, const int n, const CouplingParams *o)
{
    int i, j;
    float s, t, v, u, x, y;
    int c;
    float ratio, floorRatio;

    c = *count;
    s = 0.0f;
    ratio = o->ratio;
    floorRatio = o->floorRatio;
    for (i = 0; i < n; i++) {
        j = index[i];
        v = coupling[i];
        u = power[j];
        x = ref[j];
        y = echo[j];
        if (u > 2.0f * floor[j] && corr > 0.7f) {
            if (x > noise[j] * 4.0f || u > 4.0f * y) {
                t = scale[j] * u;
                if (t < v)
                    v += (t - v) * up;
                else
                    v *= down;
            }
        }
        if (u > peak[j] * ratio * v && u > floor[j] * floorRatio)
            c += 30;
        else if (u > y * ratio)
            c -= 5;
        else
            c--;
        s += v;
        coupling[i] = v;
    }
    *mean = s / (float)n;
    *count = c < 0 ? 0 : c > 1000 ? 1000 : c;
}
