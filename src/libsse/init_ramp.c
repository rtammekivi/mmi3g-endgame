typedef struct {
    float *f0;
    float f4;
    int f8;
    int f12;
    int f16;
    int f20;
} Ramp;

extern void fill_one(float *p, float v, int n);

int init_ramp(Ramp *o)
{
    int ret = 0;

    if (o == 0)
        ret = 0x102;
    else {
        o->f8 = ret;
        o->f20 = o->f16;
        o->f4 = (float)o->f12;
        fill_one(o->f0, 1.0f, o->f12);
    }
    return ret;
}
