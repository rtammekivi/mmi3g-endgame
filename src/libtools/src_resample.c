typedef struct SrcCfg {
    unsigned int rin;
    unsigned int rout;
    unsigned int n;
    int dir;
    int flt;
} SrcCfg;

typedef struct SrcBuf {
    short *buf;
    unsigned int err;
    unsigned int frac;
} SrcBuf;

typedef struct Src {
    unsigned short gain;
    short pad;
    unsigned int pos;
    unsigned int step;
    unsigned int fstep;
    unsigned int back;
    unsigned int fill;
    unsigned int size;
    SrcCfg cfg;
    int mode;
    int (*fwd)(short *x, void *t, unsigned int frac, unsigned int step);
    int (*bwd)(short *x, void *t, unsigned int frac, unsigned int step);
    void *tab;
    SrcBuf b;
} Src;

extern void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);

int src_convert(Src *h, short *in, unsigned int n, short *out, unsigned int *done) __asm__("FUN_00025124");
int src_convert(Src *h, short *in, unsigned int n, short *out, unsigned int *done)
{
    unsigned int pos;
    unsigned int end;
    unsigned int err;
    unsigned int step;
    unsigned int fstep;
    unsigned int frac;
    int gain;
    int (*bwd)(short *x, void *t, unsigned int frac, unsigned int step);
    int (*fwd)(short *x, void *t, unsigned int frac, unsigned int step);
    void *tab;
    unsigned int k;
    unsigned int m;

    int rc = 0x30003;

    if (done != 0) {
        *done = 0;
        if (h != 0 && out != 0) {
            rc = 0x38008;
            if (n + h->fill <= h->size) {
                if (in != 0)
                    StarRec_PAL_memcpy(h->b.buf + h->fill, in, n * 2);
                pos = h->pos;
                err = h->b.err;
                step = h->step;
                frac = h->b.frac;
                if (h->cfg.dir == 2) {
                    end = pos + h->cfg.n * step + (h->cfg.n * frac >> 15);
                } else {
                    int e = h->fill + n - h->back;

                    end = e > 0 ? (e - 1) << 15 : pos;
                }
                fstep = h->fstep;
                bwd = h->bwd;
                gain = h->gain;
                fwd = h->fwd;
                tab = h->tab;
                while (pos < end) {
                    short *x = h->b.buf + (pos >> 15);
                    unsigned int fr = pos & 0x7fff;
                    int y;

                    y = bwd(x, tab, fr, fstep);
                    y += fwd(x + 1, tab, 0x8000 - fr, fstep);
                    y = (y >> 8) * gain >> 13;
                    if (y > 32767)
                        y = 32767;
                    if (y < -32768)
                        y = -32768;
                    *out++ = y;
                    pos += step;
                    err += frac;
                    if (err > 0x7fff) {
                        pos++;
                        err -= 0x8000;
                    }
                    ++*done;
                }
                k = (pos >> 15) - h->back;
                m = h->fill + n - k;
                pos -= k << 15;
                StarRec_PAL_memcpy(h->b.buf, h->b.buf + k, m * 2);
                h->fill = m;
                h->pos = pos;
                h->b.err = err;
                rc = 0;
            }
        }
    }
    return rc;
}
