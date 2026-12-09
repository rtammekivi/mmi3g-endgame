typedef struct {
    char pad[36];
    void *f24;
} Ctx;

extern int read_floats(void *a, int b);
extern int read_int32(void *a, int b);
extern int read_int16(void *a, int b);

int dispatch_call(int a, unsigned type, Ctx *c)
{
    int ret;

    switch (type) {
    case 6:
        ret = read_floats(c->f24, a);
        break;
    case 4:
        ret = read_int32(c->f24, a);
        break;
    case 2:
        ret = read_int16(c->f24, a);
        break;
    default:
        ret = 0x301;
    }
    return ret;
}
