typedef struct {
    char pad[40];
    void *mem;
} Ctx;

extern int dispatch_call2(int a, unsigned type, Ctx *c);
extern void pool_free(void *a, void *b);

int read_table(void **out, unsigned type, unsigned d, int check, Ctx *e)
{
    int ret = 0;
    void *buf = 0;
    int a, b, c, t;

    ret = 0x304;
    if (d > 1) {
        a = 0;
        b = 0;
        c = 0;
        ret = dispatch_call2((int)&buf, type, e);
        if (ret == 0) {
            switch (type) {
            case 6:
                a = (int)((float *)buf)[0];
                b = (int)((float *)buf)[1];
                c = (int)((float *)buf)[a] * 5 + 1;
                break;
            case 4:
                a = ((int *)buf)[0];
                b = ((int *)buf)[1];
                t = ((int *)buf)[a];
                c = t * 6 + 1;
                break;
            case 2:
                a = ((short *)buf)[0];
                b = ((short *)buf)[1];
                t = ((short *)buf)[a];
                c = t * 6 + 1;
                break;
            default:
                ret = 0x301;
            }
            if (ret == 0 && (a <= 1 || d != a + b || (check != 0 && b != c))) {
                ret = 0x304;
                pool_free(e->mem, buf);
                buf = 0;
            }
        }
    }
    *out = buf;
    return ret;
}
