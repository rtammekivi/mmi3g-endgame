typedef struct BStrA {
    void *io;
    int mode;
    int w8;
    int base;
    int end;
    int pos;
} BStrA;

extern int StarRec_BStrWriteInt32(BStrA *h, unsigned int v);
extern int StarRec_BStrWriteChar(BStrA *h, char c);
extern int StarRec_IoWrite(void *io, void *p, int n, int *got);

int StarRec_BStrWriteInt8Array(BStrA *h, void *p, int n)
{
    int rc = 1;
    int w;

    if (h == 0)
        rc = 1;
    else if (p == 0)
        rc = 2;
    else if (h->mode != 1)
        rc = 7;
    else if (n < 0)
        rc = 12;
    else if (h->base != 0 && h->pos > 0 && h->pos < n + 6)
        rc = 12;
    else {
        rc = StarRec_BStrWriteInt32(h, n);
        if (rc == 0) {
            rc = StarRec_BStrWriteChar(h, 1);
            if (rc == 0) {
                rc = StarRec_BStrWriteChar(h, 0);
                if (rc == 0) {
                    if (StarRec_IoWrite(h->io, p, n, &w) != 0 || w != n)
                        rc = 12;
                    else if (h->base != 0) {
                        if (h->pos > 0)
                            h->pos -= w;
                        else if (h->pos == 0)
                            h->end += w;
                    }
                }
            }
        }
    }
    return rc;
}
