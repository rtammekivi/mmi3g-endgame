extern void internStarRec_PAL_free(void *p);

typedef struct BufB {
    int w[3];
    void *buf;
} BufB;

int free_buf_b(BufB *p) __asm__("FUN_00017950");

int free_buf_b(BufB *p)
{
    int rc = -4;

    if (p != 0) {
        internStarRec_PAL_free(p->buf);
        internStarRec_PAL_free(p);
        rc = 0;
    }
    return rc;
}
