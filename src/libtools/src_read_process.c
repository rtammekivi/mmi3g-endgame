typedef struct SRQ {
    int w0, w4, w8, w12;
    void *p16;
    void *p20;
    void *p24;
} SRQ;

typedef struct SRH {
    int w0[3];
    unsigned int w12;
    unsigned int w16;
    int w20[6];
    int w44;
    short *w48;
    int pad52[3];
    SRQ q;
} SRH;

extern int src_f24598(SRH *s, short *in, int n, int *out) __asm__("FUN_00024598");
extern int src_f259cc(void *q, short *buf, int n, short *in, int a, int *b) __asm__("FUN_000259cc");
extern int src_f252e4(void *p, int a, int *out) __asm__("FUN_000252e4");
extern int src_f250ac(void *p, int a, int *out) __asm__("FUN_000250ac");
extern int src_f25124(void *p, int a, int b, short *in, int *out) __asm__("FUN_00025124");
extern void src_f25e58(void *p, short *a, int b, int c) __asm__("FUN_00025e58");



int StarRec_SRC_Read_process(SRH *h, short *in, int n, int *outp)
{
    int rc = 0x10003;
    int loc[5];

    if (outp != 0) {
        loc[4] = 0;
        if (in != 0) {
            rc = 0x18002;
            if (h != 0) {
                SRQ *q = &h->q;
                void *r13 = q->p20;
                void *r10 = q->p16;
                loc[3] = (int)h->w48;
                if (r13 != 0) {
                    int c = h->w44;
                    rc = src_f24598(h, h->w48, c, &loc[0]);
                    if (rc == 0) {
                        if (src_f259cc(r13, (short *)loc[3], c, in, n, &loc[1]) != 0)
                            rc = 0x10003;
                        if (rc == 0)
                            loc[4] = c;
                    }
                } else if (r10 != 0) {
                    rc = src_f252e4(r10, 1, &loc[2]);
                    if (rc == 0) {
                        rc = src_f250ac(r10, loc[2], &loc[3]);
                        if (rc == 0) {
                            rc = src_f24598(h, (short *)loc[3], loc[2], &loc[0]);
                            if (rc == 0) {
                                unsigned int a = h->w12;
                                unsigned int b = h->w16;
                                if ((q->p24 != 0) & (a > b))
                                    src_f25e58(q->p24, (short *)loc[3], 0, loc[2]);
                                rc = src_f25124(r10, 0, loc[2], in, &loc[1]);
                                if ((q->p24 != 0) & (b > a))
                                    src_f25e58(q->p24, in, 0, loc[1]);
                                if (rc == 0)
                                    loc[4] = loc[2];
                            }
                        }
                    }
                } else {
                    rc = src_f24598(h, in, n, &loc[4]);
                }
            }
            *outp = loc[4];
        }
    }
    return rc;
}
