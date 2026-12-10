typedef struct BStrS {
    void *io;
    int mode;
    int w8;
    int base;
    int end;
    int pos;
} BStrS;

extern int StarRec_BStrWriteInt16(BStrS *h, short v);

int StarRec_BStrWriteString16(BStrS *h, const short *s)
{
    const short *p = s;
    short n = 0;
    int rc;

    if (h == 0)
        rc = 1;
    else if (s == 0)
        rc = 2;
    else if (h->mode != 1)
        rc = 7;
    else {
        while (*p) {
            p++;
            n++;
        }
        if (h->base != 0 && h->pos > 0 && h->pos < n * 2 + 2)
            rc = 12;
        else {
            rc = StarRec_BStrWriteInt16(h, n);
            while (rc == 0 && *s != 0)
                rc = StarRec_BStrWriteInt16(h, *s++);
        }
    }
    return rc;
}
