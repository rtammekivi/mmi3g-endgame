typedef struct SrcState {
    unsigned int w0;
    unsigned int w4;
    unsigned int w8;
    void *queue;
    void *conv;
    void *fir;
    void *filter;
} SrcState;

typedef struct SrcRates {
    int chans;
    unsigned int in;
    unsigned int out;
    unsigned int size;
    unsigned int block;
    unsigned int w28;
} SrcRates;

typedef struct Src {
    int w0;
    int mode;
    SrcRates r;
    int w32[3];
    unsigned int limit;
    short *tmp;
    unsigned int outsize;
    short *obuf;
    unsigned int f60;
    SrcState s;
} Src;

extern int conv_set(void *c, int what, unsigned int rate) __asm__("FUN_00025530");
extern void *internStarRec_PAL_realloc(void *p, unsigned int size);

int src_set_rate(Src *h, unsigned int which, unsigned int rate) __asm__("FUN_00023f94");
int src_set_rate(Src *h, unsigned int which, unsigned int rate)
{
    int rc = 0x18004;
    unsigned int n;

    if (which - 1 <= 11) {
        rc = 0x18005;
        if (which - 2 <= 1) {
            rc = 0;
            if (rate - 7900 > 40200)
                rc = 0x10003;
            if (rc == 0) {
                if (which == 2) {
                    if (h->s.conv != 0)
                        rc = conv_set(h->s.conv, 1, rate);
                    if (rc == 0)
                        h->r.in = rate;
                } else {
                    if (h->s.conv != 0)
                        rc = conv_set(h->s.conv, 2, rate);
                    if (rc == 0)
                        h->r.out = rate;
                }
                if (rc == 0 && h->mode == 1) {
                    {
                        SrcRates *r = &h->r;
                        unsigned int x = r->in * r->w28;
                        unsigned int more;

                        n = x / r->out;
                        if (n * r->out >= x)
                            more = 0;
                        else
                            more = 1;
                        n += more;
                    }
                    h->tmp = internStarRec_PAL_realloc(h->tmp, n * 2);
                    if (h->tmp != 0)
                        h->limit = n;
                    else
                        rc = 0x10005;
                }
                if (rc == 0 && h->mode == 2) {
                    {
                        SrcRates *r = &h->r;
                        unsigned int x = r->out * r->block;
                        unsigned int more;

                        n = x / r->in;
                        if (n * r->in >= x)
                            more = 0;
                        else
                            more = 1;
                        n += more;
                    }
                    h->obuf = internStarRec_PAL_realloc(h->obuf, n * 2);
                    if (h->obuf != 0)
                        h->outsize = n;
                    else
                        rc = 0x10005;
                }
            }
        }
    }
    return rc;
}
