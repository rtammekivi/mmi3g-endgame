typedef struct {
    int f0;
    int f4, f8, f12;
    void *f16;
    int f20;
    void *f24;
    int f28;
    void *f32;
    char p[12];
    int f48, f52, f56;
    char p1[32];
    float f92, f96, f100, f104, f108, f112, f116;
    char p2[20];
    float f140, f144;
    char p3[16];
    float f164, f168;
    char p4[8];
    float f180, f184;
    char p5[12];
    float f200;
    char p6[12];
    float f216, f220, f224;
} O;

extern int clear_vec(void *);
int reset_window(O *const o)
{
    int ret = 0;

    if (o == 0)
        ret = 0x101;
    else {
        o->f8 = 0;
        o->f52 = 0;
        o->f56 = o->f48;
        while (o->f56 + o->f48 <= o->f0)
            o->f56 += o->f48;
        o->f92 = 0.0f;
        o->f96 = 0.0f;
        o->f100 = 0.0f;
        o->f104 = 0.0f;
        o->f108 = 0.0f;
        o->f112 = 0.0f;
        o->f220 = 1.0f;
        o->f224 = 0.0f;
        o->f140 = 10000.0f;
        o->f144 = 10000.0f;
        o->f164 = 10000.0f;
        o->f168 = 10000.0f;
        o->f180 = 1.0f;
        o->f184 = 1.0f;
        o->f200 = 0.0f;
        o->f216 = 1.0f;
        ret = clear_vec(o->f16);
        if (ret == 0) {
            ret = clear_vec(o->f24);
            if (ret == 0)
                ret = clear_vec(o->f32);
        }
    }
    return ret;
}
