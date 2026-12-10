typedef struct BStrI {
    void *io;
    int mode;
    int w8;
    int base;
    int end;
    int pos;
    int w24;
    int endian;
} BStrI;

extern int StarRec_IoWrite(void *io, void *p, int n, int *got);
extern int StarRec_BStrWriteInt32(BStrI *h, int v);
extern int StarRec_BStrWriteChar(BStrI *h, int c);
extern void *internStarRec_PAL_malloc(unsigned int n);
extern void internStarRec_PAL_free(void *p);
extern void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);
extern int bs_swap(BStrI *h, void *p, int n, int size) __asm__("FUN_00017ca4");

int StarRec_BStrWriteInt32Array(BStrI *h, void *buf, int n, int endian)
{
    register int rc __asm__("r9");
    int got;
    void *p;
    int bytes;
    register void *t __asm__("r5") = buf;

    if (h == 0)
        rc = 1;
    else if (t == 0)
        rc = 2;
    else if (h->mode != 1)
        rc = 7;
    else {
        rc = 12;
        if (n * 4 >= 0 && (h->base == 0 || h->pos <= 0 || h->pos >= n * 4 + 6)) {
            rc = StarRec_BStrWriteInt32(h, n);
            if (rc == 0)
                rc = StarRec_BStrWriteChar(h, 4);
            if (rc == 0)
                rc = StarRec_BStrWriteChar(h, (char)endian);
            if (rc == 0) {
                p = buf;
                if (endian != h->endian) {
                    bytes = n << 2;
                    rc = 12;
                    p = internStarRec_PAL_malloc(bytes);
                    if (p != 0) {
                        if (StarRec_PAL_memcpy(p, buf, bytes) != 0)
                            rc = bs_swap(h, p, bytes, 4);
                    }
                }
                if (rc == 0) {
                    if (StarRec_IoWrite(h->io, p, n << 2, &got) != 0 || got != n << 2)
                        rc = 12;
                    else if (h->base != 0) {
                        if (h->pos > 0)
                            h->pos -= got;
                        else if (h->pos == 0)
                            h->end += got;
                    }
                }
                if (endian != h->endian) {
                    if (p != 0)
                        internStarRec_PAL_free(p);
                }
            }
        }
    }
    return rc;
}
