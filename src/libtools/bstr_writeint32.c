typedef struct BStrJ {
    void *io;
    int mode;
    int w8;
    int base;
    int end;
    int pos;
} BStrJ;

extern int StarRec_IoWrite(void *io, void *p, int n, int *got);

int StarRec_BStrWriteInt32(BStrJ *h, unsigned int v)
{
    int rc = 0;
    char buf[4];
    int n;

    if (h == 0)
        rc = 1;
    else if (h->mode != 1)
        rc = 7;
    else if (h->base != 0 && h->pos > 0 && h->pos < 4)
        rc = 12;
    else {
        buf[0] = v >> 24;
        buf[1] = v >> 16;
        buf[2] = v >> 8;
        buf[3] = v;
        if (StarRec_IoWrite(h->io, buf, 4, &n) != 0 || n != 4)
            rc = 12;
        else if (h->base != 0) {
            if (h->pos > 0)
                h->pos -= 4;
            else if (h->pos == 0)
                h->end += 4;
        }
    }
    return rc;
}
