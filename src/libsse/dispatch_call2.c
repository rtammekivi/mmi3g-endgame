typedef struct {
    char pad[36];
    void *f24;
    void *f28;
} Ctx;

extern int read_floats_n(void *a, void *b, int c);
extern int read_int32_n(void *a, void *b, int c);
extern int read_int16_n(void *a, void *b, int c);

int dispatch_call2(int a, unsigned type, Ctx *c)
{
    int ret;

    switch (type) {
    case 6:
        ret = read_floats_n(c->f28, c->f24, a);
        break;
    case 4:
        ret = read_int32_n(c->f28, c->f24, a);
        break;
    case 2:
        ret = read_int16_n(c->f28, c->f24, a);
        break;
    default:
        ret = 0x301;
    }
    return ret;
}
