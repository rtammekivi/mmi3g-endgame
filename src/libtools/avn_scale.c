typedef struct AVN {
    short max;
    int energy;
    float scale_energy;
    float scale_clip;
} AVN;

float avn_GetScaleFact(AVN *a)
{
    return a->scale_energy < a->scale_clip ? a->scale_energy : a->scale_clip;
}

int avn_Scale(short *x, int n, float scale)
{
    int i;

    for (i = 0; i < n; i++) {
        int limit = 32767;
        int v = (int)(*x * scale);

        if (v > limit)
            v = limit;
        limit = ~limit;
        if (limit < v)
            limit = v;
        *x = limit;
        x++;
    }
    return 0;
}
