double StarRec_PAL_sqrt(double x);

typedef struct AVN {
    short max;
    int energy;
    float scale_energy;
    float scale_clip;
} AVN;

int avn_ComputeScalFact(AVN *a, float x)
{
    if (a->energy > 0)
        a->scale_energy = StarRec_PAL_sqrt(x / a->energy);
    else
        a->scale_energy = 1.0f;
    if (a->max > 0)
        a->scale_clip = 32767.0f / a->max;
    else
        a->scale_clip = 1.0f;
    return 0;
}
