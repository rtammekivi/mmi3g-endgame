typedef struct BStr {
    void *io;
    int mode;
    int pos;
    int base;
    int end;
    int left;
    int w24;
    int endian;
    int w32;
    int total;
    int start;
    void *list;
    int crc;
    int scan;
} BStr;

typedef struct Block {
    int id;
    int pos;
    int len;
} Block;

extern int StarRec_IoWrite(void *io, void *p, int n, int *got);
extern int StarRec_BStrWriteInt32(BStr *h, int v);
extern int StarRec_BStrWriteChar(BStr *h, char c);
extern void *internStarRec_PAL_malloc(unsigned n);
extern void internStarRec_PAL_free(void *p);
extern void *StarRec_PAL_memcpy(void *d, const void *s, unsigned n);
extern int bstr_swap(BStr *h, void *p, int n, int size) __asm__("FUN_00017ca4");

int StarRec_BStrWriteInt16Array(BStr *h, void *buf, int n, int endian)
{
    register int rc __asm__("r9") = 1;
    int got;
    void *p;
    int bytes;

    if (h != 0) {
        rc = 2;
        if (buf != 0) {
            rc = 12;
            if (n * 2 >= 0 && (h->base == 0 || h->left <= 0 || h->left >= n * 2 + 6)) {
                rc = 7;
                if (h->mode == 1) {
                    rc = StarRec_BStrWriteInt32(h, n);
                    if (rc == 0)
                        rc = StarRec_BStrWriteChar(h, 2);
                    if (rc == 0)
                        rc = StarRec_BStrWriteChar(h, endian);
                    if (rc == 0) {
                        p = buf;
                        if (endian != h->endian) {
                            bytes = n * 2;
                            rc = 12;
                            p = internStarRec_PAL_malloc(bytes);
                            if (p != 0) {
                                if (StarRec_PAL_memcpy(p, buf, bytes) != 0)
                                    rc = bstr_swap(h, p, bytes, 2);
                            }
                        }
                        if (rc == 0) {
                            if (StarRec_IoWrite(h->io, p, n * 2, &got) != 0 || got != n * 2)
                                rc = 12;
                            else if (h->base != 0) {
                                if (h->left > 0) {
                                    if (got > h->left)
                                        rc = 12;
                                    else
                                        h->left -= got;
                                } else if (h->left == 0)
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
        }
    }
    return rc;
}
