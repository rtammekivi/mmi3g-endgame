typedef struct {
    float *f0;
    char pad4[12];
    float *f16;
    char pad20[8];
    int f28;
} Pair;

extern void fill_one(float *p, float v, int n);

int clear_pair(Pair *o)
{
    int ret = 0;

    if (o == 0)
        ret = 0x102;
    else {
        fill_one(o->f16, 0.0f, o->f28);
        fill_one(o->f0, 0.0f, o->f28);
    }
    return ret;
}
