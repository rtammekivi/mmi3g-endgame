typedef struct IoBuf {
    unsigned char *base;
    unsigned char *ptr;
    unsigned int cap;
    unsigned int len;
    int w16;
    int w20;
} IoBuf;

typedef struct IoD {
    char p0[28];
    IoBuf *b;
} IoD;

void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);

int io_fmt_default(IoD *h) __asm__("FUN_0001ab38");

int io_fmt_default(IoD *h)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else {
        IoBuf *b = h->b;
        if (b == 0)
            rc = 10;
        else if (b->w16 != 0) {
            IoBuf *q = b;
            unsigned char *p = internStarRec_PAL_calloc(1, q->cap);
            __asm__ volatile ("" : : "r"(b));
            q->base = p;
            if (p == 0)
                rc = 10;
            else {
                q->w16 = rc;
                q->ptr = p;
            }
        }
    }
    return rc;
}
