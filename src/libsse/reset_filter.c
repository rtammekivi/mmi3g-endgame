typedef struct {
    float *f0;
    char pad4[8];
    int f12;
    int f16;
    float f20;
    float f24;
    char pad28[12];
    int f40;
    int f44;
    char pad48[12];
    float f60;
    float f64;
    char pad68[12];
    float f80;
    int f84;
} Filter;

typedef struct {
    char pad[20];
    void *f20;
    char pad24[4];
    Filter *f28;
    void *f32;
} Obj;

extern void fill_one(float *p, int n, float v);
extern int clear_vec(void *v);
extern int fn_2e6e8(void *p) __asm__("FUN_0002e6e8");

int reset_filter(Obj *o)
{
    int ret = 0;

    if (o == 0)
        ret = 0x102;
    else {
        if (o->f28 != 0) {
            o->f28->f80 = 1.0f;
            o->f28->f84 = 0;
            fill_one(o->f28->f0, o->f28->f12, 0.0f);
            o->f28->f16 = 0;
            o->f28->f20 = 1.0f;
            o->f28->f24 = 1.0f;
            o->f28->f40 = 0;
            o->f28->f44 = 0;
            o->f28->f64 = 0.0f;
            o->f28->f60 = 1.0f;
        }
        if (o->f20 != 0)
            ret = clear_vec(o->f20);
        if (o->f32 != 0)
            ret = fn_2e6e8(o->f32);
    }
    return ret;
}
