typedef struct AVN {
    short max;
    int energy;
    float scale_energy;
    float scale_clip;
} AVN;

extern short clamp_abs(int limit, int value) __asm__("FUN_000296fa") __attribute__((visibility("hidden")));

int avn_ComputeMax(AVN *a, short *x, int n)
{
    int energy = 0;
    short max = 0;
    int i;
    short v;
    short s;
    int t;

    if (n <= 0)
        return 0;
    for (i = 0; i < n; i++) {
        s = *x;
        v = clamp_abs(s, 32767);
        max = max >= v ? max : v;
        t = s >> 7;
        energy += t * t;
        x++;
    }
    a->max = max >= a->max ? max : a->max;
    t = energy / n;
    a->energy = t >= a->energy ? t : a->energy;
    return 0;
}
