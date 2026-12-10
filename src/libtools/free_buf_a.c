extern void internStarRec_PAL_free(void *p);

typedef struct BufA {
    int w[3];
    void *buf;
} BufA;

int free_buf_a(BufA *p) __asm__("FUN_00017548");

int free_buf_a(BufA *p)
{
    int rc = -4;

    if (p != 0) {
        internStarRec_PAL_free(p->buf);
        internStarRec_PAL_free(p);
        rc = 0;
    }
    return rc;
}
