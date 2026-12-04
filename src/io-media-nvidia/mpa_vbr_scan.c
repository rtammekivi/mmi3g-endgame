/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: __divdi3_i4=0x08045630 __sdivsi3_i4=0x08045000 __udivsi3_i4=0x0804548c */
struct strm_ops {
    int pad0[3];
    long long (*read)(void *, void *, long long);
    int pad1;
    long long (*seek)(void *, long long, int);
    long long (*tell)(void *);
};

struct strm {
    int f0;
    struct strm_ops *ops;
    int f8;
    void *h;
};

int FUN_0808f6a0(const char *, int *) __asm__("FUN_0808f6a0");
int FUN_0808f780(const char *) __asm__("FUN_0808f780");
int FUN_08090600(const char *, int, int *, const char *) __asm__("FUN_08090600");
extern const int mpa_rates[4] __asm__("d_082a4554");

int FUN_08090040(struct strm *s, unsigned a, int b, unsigned c, long long size, int *flen, int *br,
                 int *rate)
{
    char buf[0x1344];
    int sr;
    int off;
    unsigned start;
    long long pos;
    int consumed;
    int bsum;
    int total;
    int i;
    int frames;
    int *rp;
    int k;
    long long pos2;
    char *p;
    char *ref;
    int n;
    int len;
    const char *h;
    int m25, layer, lsf, idx, r, bps;

    start = 0;
    consumed = 0;
    bsum = 0;
    total = 0;
    sr = 0;
    frames = 1;
    rp = &sr;
    if (!s || !a || !b)
        return 22;
    if (size <= 0 || (pos = s->ops->tell(s->h)) < 0)
        return 0xfa2;
    size -= c;
    if (size <= 23)
        return 22;
    for (i = 0; i < a; i++) {
        k = b;
        pos2 = c + (size / a) * i;
        if (s->ops->seek(s->h, pos2, 0) < 0)
            return 0xfa2;
        while (k > 0) {
            ref = 0;
            p = buf;
            n = s->ops->read(s->h, buf, sizeof buf);
            if (n <= 23) {
                i = a;
                break;
            }
            while (k > 0 && n > 3 && !FUN_08090600(p, n, &off, ref)) {
                if (total)
                    frames++;
                len = FUN_0808f780(p + off);
                total += len;
                bsum += FUN_0808f6a0(p + off, rp);
                if (ref)
                    rp = 0;
                ref = p + off;
                if (!bsum) {
                    if (start) {
                        h = ref;
                        m25 = 0;
                        if ((unsigned char)h[0] == 0xff)
                            m25 = (h[1] & 0xf0) == 0xe0;
                        layer = 3 - ((h[1] & 6) >> 1);
                        lsf = ((h[1] >> 3) ^ 1) & 1;
                        idx = ((unsigned char)h[2] & 0xf0) >> 4;
                        len = consumed + off - start + 4;
                        if (lsf) {
                            if (m25)
                                r = mpa_rates[idx] >> 2;
                            else
                                r = mpa_rates[idx] >> 1;
                        } else
                            r = mpa_rates[idx];
                        if (layer)
                            bps = len * r / 144;
                        else
                            bps = len * r / 12;
                        if (s->ops->seek(s->h, 0, 0) < 0)
                            return 0xfa2;
                        if (bps <= 0 || bps > 448000 || len <= 0 || sr <= 0)
                            return 48;
                        if (br)
                            *br = bps;
                        if (flen)
                            *flen = len;
                        if (rate)
                            *rate = sr;
                        return 0;
                    }
                    start = consumed + off;
                    len += 4;
                }
                k--;
                p += off + len;
                n -= off + len;
            }
            consumed += p - buf;
        }
    }
    if (s->ops->seek(s->h, pos, 0) < 0)
        return 0xfa2;
    if (!bsum || !total)
        return 48;
    if (flen)
        *flen = (unsigned)total / frames;
    if (br)
        *br = (unsigned)bsum / frames;
    if (rate)
        *rate = sr;
    return 0;
}
