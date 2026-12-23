typedef struct {
    int f0;
    unsigned f4;
    short f8, f10;
} Lim;

extern int get_limits(void *, int, int *, void *) __asm__("FUN_0001196c");

int merge_limits(void *const *const h, const int a, const int idx, const unsigned short n, Lim *out)
{
    int size = 12;
    Lim t;
    int i;
    int ret = 0x102;

    if (h != 0) {
        if (idx == -1) {
            ret = get_limits(h[0], a, &size, out);
            if (ret == 0 && n > 1) {
                Lim *const p = &t;

                for (i = 1; i < n; i++) {
                    ret = get_limits(h[i], a, &size, p);
                    out->f8 = p->f8 > out->f8 ? p->f8 : out->f8;
                    out->f10 = out->f10 <= p->f10 ? out->f10 : p->f10;
                    out->f4 = out->f4 >= p->f4 ? out->f4 : p->f4;
                }
            }
        } else if (idx >= 0 && idx < n)
            ret = get_limits(h[idx], a, &size, out);
        else
            ret = 0x10c;
    }
    return ret;
}
