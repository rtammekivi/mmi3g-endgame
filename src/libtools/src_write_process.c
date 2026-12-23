typedef struct SrcState {
    unsigned int w0;
    unsigned int w4;
    unsigned int w8;
    void *queue;
    void *conv;
    void *fir;
    void *filter;
} SrcState;

typedef struct Src {
    int w0;
    int mode;
    int chans;
    unsigned int in;
    unsigned int out;
    unsigned int size;
    unsigned int block;
    unsigned int w28;
    int w32[3];
    unsigned int limit;
    short *tmp;
    unsigned int outsize;
    short *obuf;
    unsigned int f60;
    SrcState s;
} Src;

extern int queue_put(void *q, const short *in, unsigned int n, unsigned int *done) __asm__("FUN_00024e44");
extern int src_fir4(void *f, const short *in, unsigned int n, short *out, unsigned int size, unsigned int *done) __asm__("FUN_000259cc");
extern int src_convert(void *c, const short *in, unsigned int n, short *out, unsigned int *done) __asm__("FUN_00025124");
extern void src_filter(void *f, short *buf, const short *in, unsigned int n) __asm__("FUN_00025e58");

int StarRec_SRC_Write_process(Src *h, const short *in, unsigned int n, unsigned int *used)
{
    unsigned int done[2];
    unsigned int lost;
    int rc = 0x10003;

    if (used != 0) {
        done[0] = 0;
        if (in == 0) {
            if (n == 0) {
                h->w0 = 1;
                rc = 0;
            }
        } else {
            rc = 0x18002;
            if (h != 0) {
                void *conv;
                short *buf;
                void *queue;

                h->w0 = 0;
                conv = h->s.conv;
                queue = h->s.queue;
                lost = 0;
                if (conv == 0 && h->s.fir == 0) {
                    rc = queue_put(queue, in, n, &done[0]);
                    lost = n - done[0];
                } else {
                    SrcState *q;

                    buf = h->obuf;
                    q = &h->s;

                    if (q->fir != 0) {
                        int r = src_fir4(q->fir, in, n, buf, h->outsize, &done[0]);

                        rc = 0;
                        if (r != 0)
                            rc = 0x10003;
                    } else {
                        unsigned int a;
                        unsigned int b;

                        a = h->in;
                        b = h->out;
                        if ((q->filter != 0) & (a > b))
                            src_filter(q->filter, (short *)in, 0, n);
                        rc = src_convert(conv, in, n, buf, &done[0]);
                        if ((q->filter != 0) & (b > a))
                            src_filter(q->filter, buf, 0, done[0]);
                    }
                    if (rc == 0) {
                        rc = queue_put(queue, buf, done[0], &done[1]);
                        lost = done[0] - done[1];
                    }
                }
                if (lost != 0) {
                    h->f60++;
                    h->s.w0 += lost;
                }
            }
        }
        *used = done[0];
    }
    return rc;
}
