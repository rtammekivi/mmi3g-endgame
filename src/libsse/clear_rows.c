typedef struct {
    float *f0;
    float *f4;
    char pad8[4];
    float f12[7];
    float f40[7];
    int f68;
} Row;

typedef struct {
    int f0;
    char pad4[4];
    int f8;
    int f12;
    Row *f16;
} Rows;

extern void fill_one(float *p, float v, int n);

int clear_rows(Rows *o)
{
    int ret = 0;
    int i;

    if (o == 0)
        ret = 0x102;
    else {
        o->f8 = 0;
        for (i = 0; i < o->f12; i++) {
            fill_one(o->f16[i].f12, 0.0f, 7);
            fill_one(o->f16[i].f40, 0.0f, 7);
            o->f16[i].f68 = 0;
            fill_one(o->f16[i].f0, 0.0f, o->f0);
            fill_one(o->f16[i].f4, 0.0f, o->f0);
        }
    }
    return ret;
}
