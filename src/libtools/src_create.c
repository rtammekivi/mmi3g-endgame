typedef struct SrcCfg {
    unsigned int a, b, c, d;
    int e;
} SrcCfg;

typedef struct Src {
    int w0, w4, w8, w12, w16, w20, w24;
    SrcCfg cfg;
    int mode;
    void *f52;
    void *f56;
    void *w60;
    void *buf;
    int w68;
    int w72;
} Src;

extern void *internStarRec_PAL_calloc(unsigned n, unsigned s);
extern void *StarRec_PAL_memcpy(void *d, const void *s, unsigned n);
extern void *StarRec_PAL_memset(void *p, int c, unsigned n);
extern void *src_param_med(void) __attribute__((visibility("hidden")));
extern int src_setup(Src *h, unsigned a, unsigned b) __asm__("FUN_00025414") __attribute__((visibility("hidden")));
extern void src_free_inner(Src **h) __asm__("FUN_00025390") __attribute__((visibility("hidden")));
extern int fir_down(void) __asm__("FUN_00025734") __attribute__((visibility("hidden")));
extern int fir_down2(void) __asm__("FUN_00025780") __attribute__((visibility("hidden")));
extern int fir_up(void) __asm__("FUN_000257ca") __attribute__((visibility("hidden")));
extern int fir_up2(void) __asm__("FUN_00025820") __attribute__((visibility("hidden")));

static __inline__ __attribute__((always_inline)) int src_check(SrcCfg *c)
{
    int r = c->a - 7900 <= 40200 ? 0 : 0x30003;
    if (r == 0)
        r = c->b - 7900 > 40200 ? 0x30003 : 0;
    if (r == 0)
        r = c->c - 2 > 1022 ? 0x30003 : 0;
    if (r == 0)
        r = c->d - 1 > 1 ? 0x30003 : 0;
    return r;
}

int src_create(Src **out, SrcCfg *cfg) __asm__("FUN_000255d0");

int src_create(Src **out, SrcCfg *cfg)
{
    Src *h;
    int rc = 0x30003;

    if (out != 0) {
        h = 0;
        if (cfg != 0) {
            rc = src_check(cfg);
            if (rc == 0) {
                rc = 0x80030005;
                h = internStarRec_PAL_calloc(1, 76);
                if (h != 0) {
                    StarRec_PAL_memcpy(&h->cfg, cfg, 20);
                    if (h->cfg.e == 0)
                        h->w60 = src_param_med();
                    else
                        h->w60 = (void *)cfg->e;
                    if (cfg->a > cfg->b) {
                        h->mode = 1;
                        h->f56 = fir_up;
                        h->f52 = fir_up2;
                    } else {
                        h->mode = 2;
                        h->f56 = fir_down;
                        h->f52 = fir_down2;
                    }
                    rc = src_setup(h, cfg->a, cfg->b);
                    if (rc == 0) {
                        h->w4 = h->w16 << 15;
                        h->w68 = 0;
                        StarRec_PAL_memset(h->buf, 0, h->w20 * 2);
                    } else
                        src_free_inner(&h);
                }
            }
        }
        *out = h;
    }
    return rc;
}
