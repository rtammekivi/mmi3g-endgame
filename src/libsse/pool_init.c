typedef struct {
    int f0;
    char *f4;
    int f8;
} Hdr;

extern int fft_workspace_size(int n, unsigned *out);

int pool_init(int n, Hdr *h, unsigned size, Hdr **out)
{
    int ret = 0;
    unsigned need = 0;

    if (out == 0)
        ret = 2;
    else {
        *out = 0;
        ret = fft_workspace_size(n, &need);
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
