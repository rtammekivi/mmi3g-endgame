/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hd_mb {
    unsigned short f0;
};

struct hd_slc {
    char pad[0xecc];
    unsigned long type;
};

static inline int hd_failed(int r)
{
    return r < 0;
}

class hd_dxva2 {
public:
    virtual int v0();
    int f4, f8, f12, f16, f20, f24, f28;
    short cbf[3];
    int f40, f44, f48, f52, f56, f60;
    int f64, f68, f72, f76, f80, f84, f88, f92, f96, f100, f104;
    hd_mb *mb;
    unsigned char *pps;
    hd_slc *slc;
    int f120, f124, f128;
    int hist[5];
    int hdr(int *b, int *c, short **d, unsigned char **a) __asm__("FUN_0824df00");
    void slice(int b, int x, int y, int z) __asm__("FUN_0824e820");
    void mbs(int x, int c, int n, int h) __asm__("FUN_0824ecc0");
    int seq(short *o) __asm__("FUN_0824f320");
    int pic(short *o) __asm__("FUN_0824f3a0");
    int resid4(short *o) __asm__("FUN_0824f5e0");
    int resid8(short *o) __asm__("FUN_0824f6e0");
    void build(short *o, int *len, unsigned char *w, int *hlen) __asm__("FUN_0824f7e0");
    void decode(int v, hd_mb *m, unsigned char *p, hd_slc *s, int x, int y, int z) __asm__("FUN_0824e680");
};

void hd_dxva2::decode(int v, hd_mb *m, unsigned char *p, hd_slc *s, const int x, int y, int z)
{
    unsigned char *a;
    int b, c;
    short *d;
    f8 = v;
    mb = m;
    pps = p;
    slc = s;
    cbf[0] = 0;
    cbf[1] = 0;
    cbf[2] = 0;
    if (hd_failed(hdr(&b, &c, &d, &a)))
        return;
    int n = 0;
    int h = 0;
    switch (slc->type) {
    case 0:
        n = seq(d);
        break;
    case 1:
        n = pic(d);
        break;
    case 2:
        if (mb->f0 & 16)
            n = resid8(d);
        else
            n = resid4(d);
        break;
    case 3:
        build(d, &n, a, &h);
        break;
    }
    slice(b, x, y, z);
    mbs(x, c, n, h);
    f88 += n;
    f100 += h;
    hist[2] = hist[1];
    hist[1] = hist[0];
    hist[0] = slc->type != 3;
    hist[4] = hist[3];
    hist[3] = pps[6] != 0;
}
