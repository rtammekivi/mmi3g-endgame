extern void *StarRec_PAL_memset(void *p, int c, unsigned int n);

typedef struct SrcClr {
    void *buf;
    float *len;
} SrcClr;

void src_clear_buf(SrcClr *h) __asm__("FUN_00025de4");

void src_clear_buf(SrcClr *h)
{
    if (h != 0)
        StarRec_PAL_memset(h->buf, 0, (unsigned int)*h->len << 3);
}
