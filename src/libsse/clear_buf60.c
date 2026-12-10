typedef struct {
    char pad0[4];
    int f4;
    char pad8[4];
    int f12;
    char pad16[44];
    float *f60;
} Buf;

extern void fill_one(float *p, float v, int n);

int clear_buf60(Buf *o)
{
    int ret = 0;

    if (o == 0)
        ret = 0x102;
    else {
        fill_one(o->f60, 0.0f, o->f12);
        o->f4 = ret;
    }
    return ret;
}
