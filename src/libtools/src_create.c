typedef struct SrcFilter {
    int w0[2];
    int w8;
    int w12;
    int w16[3];
    int w28;
} SrcFilter;

typedef struct SrcParams {
    unsigned int bypass;
    unsigned int rin;
    unsigned int rout;
    unsigned int size;
    unsigned int nin;
    unsigned int nout;
    unsigned int chans;
    int w28;
    SrcFilter *flt;
} SrcParams;

typedef struct SrcFir {
    unsigned int rin;
    unsigned int rout;
    unsigned int n;
    int *w12;
} SrcFir;

typedef struct SrcConv {
    unsigned int rin;
    unsigned int rout;
    unsigned int n;
    int dir;
    SrcFilter *flt;
} SrcConv;

typedef struct Src {
    int w0;
    int mode;
    SrcParams p;
    unsigned int nin;
    short *bin;
    unsigned int nout;
    short *bout;
    int w60[4];
    void *queue;
    void *conv;
    void *fir;
    void *post;
} Src;

extern void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
extern void *internStarRec_PAL_malloc(unsigned int size);
extern void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);
extern unsigned int q_new(void **q, unsigned int size, int dir);
extern SrcFilter *StarRec_SRC_AddrOfMedFilterParamSet(void);
extern unsigned int src_conv_create(void **h, SrcConv *q) __asm__("FUN_000255d0");
extern int src_buf_create(void **h, SrcFir *q) __asm__("FUN_000258c0");
extern int src_post_create(void **h, unsigned int rin, unsigned int rout, int n) __asm__("FUN_00025bb4");
extern void src_free(Src **h) __asm__("FUN_00024148");

static inline unsigned int src_check(SrcParams *p)
{
    unsigned int rc = p->bypass <= 1 ? 0 : 0x10003;

    if (rc == 0 && p->rin - 7900 > 40200)
        rc = 0x10003;
    if (rc == 0 && p->rout - 7900 > 40200)
        rc = 0x10003;
    if (rc == 0 && p->chans - 1 > 1)
        rc = 0x10003;
    if (rc == 0 && p->size - 2 > 0xfffe)
        rc = 0x10003;
    return rc;
}

unsigned int src_open(Src **out, SrcParams *p, int mode) __asm__("FUN_00024244");
unsigned int src_open(Src **out, SrcParams *p, int mode)
{
    SrcConv q;
    SrcFir fir;
    Src *h;
    unsigned int rc;
    int dir;

    rc = src_check(p);
    if (rc == 0) {
        rc = 0x80020005;
        h = internStarRec_PAL_calloc(1, 92);
        if (h != 0) {
            dir = mode == 1 ? 1 : 2;
            h->mode = mode;
            StarRec_PAL_memcpy(&h->p, p, sizeof(SrcParams));
            rc = q_new(&h->queue, p->size, dir);
            if (rc == 0) {
                if (p->rin != p->rout || p->bypass == 1) {
                    SrcParams *c = &h->p;
                    unsigned int a;
                    unsigned int b;
                    unsigned int t;

                    if (c->flt == 0)
                        c->flt = StarRec_SRC_AddrOfMedFilterParamSet();
                    if (dir == 1) {
                        b = c->nout;
                        t = b * c->rin;
                        a = t / c->rout;
                        if (a * c->rout < t)
                            a++;
                    } else {
                        a = c->nin;
                        t = a * c->rout;
                        b = t / c->rin;
                        if (b * c->rin < t)
                            b++;
                    }
                    h->bin = internStarRec_PAL_malloc(a * 2);
                    h->bout = internStarRec_PAL_malloc(b * 2);
                    if (h->bout != 0 && h->bin != 0) {
                        h->nin = a;
                        h->nout = b;
                    } else
                        rc = 0x10005;
                    if (c->flt != 0 && c->flt->w28 != 0 && c->bypass == 0) {
                        fir.rin = c->rin;
                        fir.rout = c->rout;
                        fir.w12 = c->flt->w16;
                        if (dir == 1 && fir.rout != fir.rout / fir.rin * fir.rin)
                            rc = 0x10003;
                        else
                            fir.n = a;
                        if (rc == 0 && src_buf_create(&h->fir, &fir) != 0)
                            rc = 0x10003;
                    } else if (c->flt != 0 && c->flt->w8 != 0) {
                        q.rin = c->rin;
                        q.rout = c->rout;
                        if (dir == 1) {
                            q.n = b;
                            q.dir = 2;
                        } else {
                            q.n = a;
                            q.dir = 1;
                        }
                        q.flt = c->flt;
                        rc = src_conv_create(&h->conv, &q);
                        h->post = 0;
                        if (rc == 0 && c->flt != 0 && c->flt->w12 != 0)
                            src_post_create(&h->post, c->rin, c->rout, c->flt->w12);
                    } else
                        rc = 0x10003;
                }
            }
            if (rc == 0)
                *out = h;
            else
                src_free(&h);
        }
    }
    return rc;
}
