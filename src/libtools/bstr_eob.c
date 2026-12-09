typedef struct BStr {
    void *io;
    int closed;
    int w8;
    int base;
    int w16;
    int end;
} BStr;

extern int StarRec_IoTell(void *io, int *pos);

int StarRec_BStrEndOfBlock(BStr *h, int *out)
{
    int rc = 0;
    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else if (h->closed != 0)
        rc = 7;
    else
        *out = (rc >= h->end);
    return rc;
}

int StarRec_BStrBlockGetPos(BStr *h, int *out)
{
    int rc = 0;
    int pos = 0;
    int v;
    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else if (h->base == 0)
        rc = 12;
    else if (StarRec_IoTell(h->io, &pos) != 0)
        rc = 12;
    else {
        v = pos - h->base - 4;
        *out = v;
        if (v < 0)
            rc = 12;
    }
    return rc;
}
