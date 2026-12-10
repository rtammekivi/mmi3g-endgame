typedef struct BStrR {
    void *io;
    int closed;
    int w8;
    int base;
    int end;
    int pos;
} BStrR;

extern int StarRec_IoRead(void *io, void *p, int n, int *got);

int StarRec_BStrReadInt32(BStrR *h, int *out)
{
    int rc = 0;
    unsigned char buf[4];
    int n;

    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else if (h->closed != 0)
        rc = 7;
    else if ((h->base != 0 && h->pos <= 3) || StarRec_IoRead(h->io, buf, 4, &n) != 0 || n != 4)
        rc = 12;
    else {
        h->pos -= 4;
        *out = (buf[0] << 24) | (buf[1] << 16) | (buf[2] << 8) | buf[3];
    }
    return rc;
}
