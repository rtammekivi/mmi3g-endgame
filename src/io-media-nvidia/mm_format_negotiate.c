/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: memcmp=0x08045828 */
struct mm_format {
    int v[0x460 / 4];
};

struct mm_src_ops {
    int pad[3];
    int (*enumerate)(void *obj, struct mm_format *fmt, int *iter);
    int (*match)(void *obj, struct mm_format *fmt, struct mm_format *ref);
};

struct mm_dst_ops {
    int pad[3];
    int (*enumerate)(void *obj, struct mm_format *fmt, int first, int *iter);
};

int memcmp(const void *a, const void *b, unsigned n);
int fmt_negotiate(void *src, struct mm_src_ops *sops, void *dst, struct mm_dst_ops *dops, struct mm_format *out) __asm__("FUN_08085500");

int fmt_negotiate(void *src, struct mm_src_ops *sops, void *dst, struct mm_dst_ops *dops, struct mm_format *out)
{
    struct mm_format ref;
    struct mm_format fmt;
    int diter;
    int siter;
    int best = 0;
    int first;
    int n;
    int r;

    if (src == 0 || sops == 0)
        return 22;
    if (dst == 0 || dops == 0 || out == 0)
        return 22;
    siter = 0;
    while (sops->enumerate(src, &ref, &siter) > 0) {
        __asm__ volatile ("");
        __asm__ volatile ("");
        first = 1;
        diter = 0;
        do {
            fmt = ref;
            n = dops->enumerate(dst, &fmt, first, &diter);
            if (n > 0) {
                if (!first && memcmp(&fmt, &ref, sizeof ref))
                    break;
                r = sops->match(src, &fmt, &ref);
                if (r <= 0)
                    first = 0;
                else {
                    n += r;
                    if (n > best) {
                        best = n;
                        *out = fmt;
                    }
                }
            }
        } while (n > 0);
    }
    if (!best)
        return 0xfa4;
    return 0;
}
