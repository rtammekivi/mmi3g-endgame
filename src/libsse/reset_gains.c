typedef struct {
    int f0;
    char pad4[156];
    float *f160;
    float **f164;
    float *f168;
    float *f172;
    float *f176;
    char pad180[4];
    int f184;
    int f188;
    int f192;
    int f196;
    char pad200[4];
    float f204;
    char pad208[4];
    int f212;
    int f216;
    char pad220[4];
    void *f224;
} Gains;

extern void fill_one(float *p, float v, int n);
extern void *StarRec_PAL_memset(void *p, int c, unsigned int n);
extern int fn_2f404(void *a, void *b) __asm__("FUN_0002f404");

int reset_gains(Gains *o)
{
    int ret = 0;
    unsigned int i;

    if (o == 0)
        ret = 0x102;
    else {
        o->f192 = 0;
        o->f188 = 0;
        o->f196 = 0;
        o->f204 = 1.0f;
        o->f184 = 0;
        fill_one(o->f168, 1.0f, o->f0);
        if (o->f164 != 0) {
            for (i = 0; i < 2; i++)
                fill_one(o->f164[i], 1.0f, o->f0);
        }
        fill_one(o->f160, 1.0f, o->f0);
        fill_one(o->f176, 1.0f, o->f0);
        if (o->f172 != 0)
            fill_one(o->f172, 1.0f, o->f0);
        fn_2f404((void *)o->f216, (void *)o->f212);
        StarRec_PAL_memset(o->f224, 0, o->f0);
    }
    return ret;
}
