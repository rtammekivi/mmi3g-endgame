void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);

typedef struct AVN {
    short max;
    int energy;
    float scale_energy;
    float scale_clip;
} AVN;

int avn_Reset(AVN **h)
{
    AVN *a = *h;

    if (a != 0) {
        a->energy = 0;
        a->max = 0;
        a->scale_energy = 1.0f;
        a->scale_clip = 1.0f;
    }
    return 0;
}

int avn_Init(AVN **h)
{
    *h = internStarRec_PAL_calloc(1, sizeof(AVN));
    if (*h == 0)
        return 1;
    avn_Reset(h);
    return 0;
}
