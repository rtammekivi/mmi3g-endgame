typedef struct {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    char pad20[8];
    float *f28;
    float *f32;
    char pad36[4];
    short f40;
    char pad42[14];
    float **f56;
    float **f60;
    int f64;
    float **f68;
    char pad72[12];
    float *f84;
    float *f88;
    float *f92;
    char pad96[8];
    int f104;
    short f108;
    short f110;
    char pad112[22];
    short f134;
    int f136;
    char pad140[40];
    float *f180;
    float *f184;
    float *f188;
    float *f192;
    float *f196;
    float *f200;
    int f204;
    char pad208[12];
    float f220;
    int f224;
    char pad228[20];
    int f248;
} Levels;

extern void fill_one(float *p, float v, int n);
extern void fill_float(float *p, float v, int n);

int reset_levels(Levels *o)
{
    int ret = 0;
    int i;

    if (o == 0)
        ret = 0x102;
    else {
        o->f40 = ret;
        o->f108 = ret;
        o->f110 = ret;
        o->f136 = ret;
        o->f64 = ret;
        o->f134 = ret;
        if (o->f16 == 0 && o->f12 != 1) {
            fill_one(o->f28, 1000.0f, o->f0);
            fill_one(o->f32, 1000.0f, o->f0);
            fill_one(o->f84, 0.2f, o->f104);
            fill_one(o->f88, 1000.0f, o->f104);
            fill_one(o->f92, 1000.0f, o->f104);
            for (i = 0; i < o->f8; i++) {
                fill_one(o->f56[i], 1.0f, 5);
                fill_one(o->f60[i], 10000.0f, 5);
            }
            for (i = 0; i < o->f8; i++)
                fill_float(o->f68[i], 0.0f, o->f4);
        }
        if (o->f180 != 0) {
            for (i = 0; i < o->f8; i++) {
                o->f180[i] = 5000.0f;
                o->f184[i] = 5000.0f;
                o->f188[i] = 5000.0f;
                o->f192[i] = 5000.0f;
                o->f196[i] = 5000.0f;
                o->f200[i] = 5000.0f;
            }
            o->f204 = 0;
            o->f248 = 0;
            o->f220 = 0.0f;
            o->f224 = 0;
        }
    }
    return ret;
}
