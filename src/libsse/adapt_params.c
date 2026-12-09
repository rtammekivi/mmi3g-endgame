typedef struct {
    char pad0[0x1cc];
    short f1cc;
    char pad1ce[2];
    float f1d0;
    float f1d4;
    short f1d8;
    char pad1da[2];
    float f1dc;
    float f1e0;
    char pad1e4[12];
    float f1f0;
    float f1f4;
    float f1f8;
} Params;

void adapt_params(Params *o, float s)
{
    short v;
    short *p;
    float f;
    float *q;

    if (o->f1dc != 0.0f) {
        p = &o->f1d8;
        v = (int)(o->f1dc * s + o->f1e0);
        *p = v < 3000 ? 3000 : v > 16000 ? 16000 : v;
    }
    if (o->f1d0 != 0.0f) {
        p = &o->f1cc;
        v = (int)(o->f1d0 * s + o->f1d4);
        *p = v < 3000 ? 3000 : v > 8000 ? 8000 : v;
    }
    if (o->f1f8 != 0.0f) {
        q = &o->f1f0;
        f = o->f1f8 * s + o->f1f4;
        *q = f < 1.0f ? 1.0f : f > 5000.0f ? 5000.0f : f;
    }
}
