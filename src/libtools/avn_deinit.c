void internStarRec_PAL_free(void *ptr);

typedef struct AVN {
    short max;
    int energy;
    float scale_energy;
    float scale_clip;
} AVN;

int avn_DeInit(AVN **h)
{
    if (*h != 0) {
        internStarRec_PAL_free(*h);
        *h = 0;
    }
    return 0;
}

int avn_GetMaxEnergy(AVN *a)
{
    return a->energy;
}

short avn_GetMaxSampleValue(AVN *a)
{
    return a->max;
}

float avn_GetScaleFactEnergy(AVN *a)
{
    return a->scale_energy;
}

float avn_GetScaleFactClip(AVN *a)
{
    return a->scale_clip;
}
