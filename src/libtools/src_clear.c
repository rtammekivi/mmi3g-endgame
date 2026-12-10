extern void *StarRec_PAL_memset(void *p, int c, unsigned int n);

typedef struct SRCC {
    int w0[4];
    int f16, f20;
    void *p24;
} SRCC;

void src_clear(SRCC *h) __asm__("FUN_0002598c");

void src_clear(SRCC *h)
{
    if (h != 0)
        StarRec_PAL_memset(h->p24, 0, (h->f20 + h->f16) * 4);
}
