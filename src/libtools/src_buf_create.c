extern void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);

typedef struct SrcFilter {
    int num;
    int den;
    int len;
    void *tab;
} SrcFilter;

typedef struct SrcBufParams {
    int rate_in;
    int rate_out;
    int size;
    SrcFilter *filter;
} SrcBufParams;

typedef struct SrcBuf {
    void *tab;
    int len;
    int rate_in;
    int rate_out;
    int size;
    int taps;
    int *data;
} SrcBuf;

extern int src_buf_free(SrcBuf **h) __asm__("FUN_00025878");

int src_buf_create(SrcBuf **h, SrcBufParams *q) __asm__("FUN_000258c0");

int src_buf_create(SrcBuf **h, SrcBufParams *q)
{
    int rc = 0;

    if (q->size == 0)
        rc = 1;
    if (*h != 0)
        rc = 2;
    if (rc == 0) {
        *h = internStarRec_PAL_calloc(1, sizeof(SrcBuf));
        if (*h == 0) {
            rc = 3;
        } else {
            (*h)->rate_in = q->rate_in;
            (*h)->rate_out = q->rate_out;
            (*h)->size = q->size;
        }
        if (rc == 0) {
            SrcFilter *f = q->filter;

            if (f->num * q->rate_in == f->den * q->rate_out) {
                SrcBuf *b = *h;

                b->tab = f->tab;
                b->len = f->len;
                b->taps = ((unsigned int)f->len >> 2) - 1;
                if ((b->len & 3) != 0) {
                    rc = 4;
                } else {
                    b->data = internStarRec_PAL_calloc(b->taps + b->size, 4);
                    if ((*h)->data == 0)
                        rc = 3;
                }
            } else {
                rc = 5;
            }
        }
    }
    if (rc != 0)
        src_buf_free(h);
    return rc;
}
