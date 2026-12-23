typedef struct {
    char p[16];
    float f16;
    float *f20;
    float *f24;
    char p1[8];
    float *f36;
} Z;

typedef struct {
    char p[16];
    int n;
    int f20;
    float *f24;
    char p1[8];
    void *f36;
    char p2[8];
    int f48[7];
    unsigned char f76;
} O;

static int fill_one(float *, float, int);
static int clear_vec(void *);
static void init_limits(void *);
int reset_state(O *const o)
{
    int ret = 0;

    if (o == 0)
        ret = 0x102;
    else {
        fill_one(o->f24, 0.0f, o->n);
        o->f20 = 0;
        o->f76 = 1;
        clear_vec(o->f36);
        init_limits(o->f48);
    }
    return ret;
}
