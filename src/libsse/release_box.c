typedef struct {
    void *f0;
} Box;

static void fn_27180(void *a, void *b) __asm__("FUN_00027180");
void fill_one(float *p, int n, float v);

int release_box(void *a, Box **pp)
{
    if (pp != 0 && *pp != 0) {
        fn_27180(a, (*pp)->f0);
        fn_27180(a, *pp);
        *pp = 0;
    }
    return 0;
}

typedef struct {
    float *f0;
    short f4;
} Vec;

int clear_vec(Vec *v)
{
    int ret = 0;

    if (v == 0)
        ret = 0x101;
    else if (v->f0 != 0)
        fill_one(v->f0, v->f4 << 2, 0.0f);
    return ret;
}
