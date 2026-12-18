typedef struct BStrR {
    void *io;
    int closed;
    int w8;
    int base;
    int end;
    int pos;
} BStrR;

extern int StarRec_IoRead(void *io, void *p, int n, int *got);

int StarRec_BStrReadInt16(BStrR *h, short *out)
{
    int rc = 0;
    unsigned char buf[2];
    int n;

    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else if (h->closed != 0)
        rc = 7;
    else if ((h->base != 0 && h->pos <= 1) || StarRec_IoRead(h->io, buf, 2, &n) != 0 || n != 2)
        rc = 12;
    else {
        h->pos -= 2;
        *out = (buf[0] << 8) | buf[1];
    }
    return rc;
}
