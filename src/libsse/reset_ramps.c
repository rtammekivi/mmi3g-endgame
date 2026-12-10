typedef struct {
    char pad0[20];
    int f20;
    int f24;
    char pad28[4];
    void *f32;
    char pad36[8];
    float *f44;
    char pad48[12];
    void *f60;
    char pad64[8];
    void *f72;
} Ramps;

extern void fill_one(float *p, float v, int n);
extern int clear_vec(void *v);
extern int init_ramp(void *o);
extern int init_obj_b(void *o);

int reset_ramps(Ramps *o)
{
    int ret = 0;

    if (o == 0)
        ret = 0x102;
    else {
        fill_one(o->f44, 0.0f, o->f20);
        o->f24 = ret;
        clear_vec(o->f32);
        if (o->f60 != 0)
            init_ramp(o->f60);
        if (o->f72 != 0)
            init_obj_b(o->f72);
    }
    return ret;
}
