typedef struct BStrW {
    void *io;
    int mode;
    int w8;
    int base;
    int end;
    int pos;
} BStrW;

extern int StarRec_IoWrite(void *io, void *p, int n, int *got);

int StarRec_BStrWriteChar(BStrW *h, char ch)
{
    int rc = 0;
    char c = ch;
    int n;

    if (h == 0)
        rc = 1;
    else if (h->mode != 1)
        rc = 7;
    else if (StarRec_IoWrite(h->io, &c, 1, &n) != 0 || n != 1)
        rc = 12;
    else if (h->base != 0) {
        if (h->pos > 0)
            h->pos--;
        else if (h->pos == 0)
            h->end++;
    }
    return rc;
}
