typedef struct BStrC {
    void *io;
    int closed;
    int w8;
    int base;
    int end;
    int pos;
} BStrC;

extern int StarRec_IoRead(void *io, void *p, int n, int *got);

int StarRec_BStrReadChar(BStrC *h, char *out)
{
    int rc = 0;
    int n;

    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else if (h->closed != 0)
        rc = 7;
    else if ((h->base != 0 && h->pos <= 0) || StarRec_IoRead(h->io, out, 1, &n) != 0 || n != 1)
        rc = 12;
    else
        h->pos--;
    return rc;
}
