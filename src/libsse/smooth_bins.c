typedef struct {
    char pad0[28];
    int n;
} Bins;

void smooth_bins(const Bins *const o, float *const a)
{
    int i;
    const int last = o->n - 1;
    float prev = a[1];

    for (i = 1; i < last; i++) {
        const float t = prev;

        prev = a[i];
        a[i] = (t + (a[i] + a[i + 1])) * (1.0f / 3.0f);
    }
    a[last] = (prev + a[last]) * 0.5f;
}
