typedef struct {
    int f0;
    char *f4;
    int f8;
} Hdr;

extern int fn_30f44(int n, unsigned *out) __asm__("FUN_00030f44");

int pool_init(int n, Hdr *h, unsigned size, Hdr **out)
{
    int ret = 0;
    unsigned need = 0;

    if (out == 0)
        ret = 2;
    else {
        *out = 0;
        ret = fn_30f44(n, &need);
        if (ret == 0) {
            if (need > size)
                ret = 1;
            else {
                h->f4 = (char *)h + 16;
                *out = h;
                h->f0 = n;
                h->f8 = 1;
            }
        }
    }
    return ret;
}
