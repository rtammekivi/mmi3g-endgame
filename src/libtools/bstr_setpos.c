typedef struct BStr {
    void *io;
    int closed;
    int w8;
    int base;
    int end;
    int pos;
} BStr;

extern int StarRec_IoSeek(void *io, int off, int whence);



int StarRec_BStrBlockSetPos(BStr *h, int pos)
{
    int rc = 0;
    int end;
    int d;
    if (h == 0)
        rc = 1;
    else if (pos < 0)
        rc = 2;
    else if (h->closed == 0) {
        end = h->end;
        if (pos > end)
            rc = 2;
        else {
            d = pos - (end - h->pos);
            if (StarRec_IoSeek(h->io, d, 1) != 0)
                rc = 12;
            else
                h->pos -= d;
        }
    } else if (h->closed == 1) {
        if (pos > h->end)
            rc = 2;
        else if (StarRec_IoSeek(h->io, h->base + pos + 4, 0) != 0)
            rc = 12;
        else
            h->pos = h->end - pos;
    } else
        rc = 7;
    return rc;
}
