typedef struct BStrI {
    void *io;
    int mode;
    int w8;
    int base;
    int end;
    int pos;
} BStrI;

extern int StarRec_IoWrite(void *io, void *p, int n, int *got);

int StarRec_BStrWriteInt16(BStrI *h, short v)
{
    int rc = 0;
    char buf[2];
    int n;

    if (h == 0)
        rc = 1;
    else if (h->mode != 1)
        rc = 7;
    else if (h->base != 0 && h->pos > 0 && h->pos < 2)
        rc = 12;
    else {
        buf[0] = v >> 8;
        buf[1] = v;
        if (StarRec_IoWrite(h->io, buf, 2, &n) != 0 || n != 2)
            rc = 12;
        else if (h->base != 0) {
            if (h->pos > 0)
                h->pos -= 2;
            else if (h->pos == 0)
                h->end += 2;
        }
    }
    return rc;
}
