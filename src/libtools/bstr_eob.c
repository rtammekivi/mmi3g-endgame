typedef struct BStr {
    int w0;
    int closed;
    int w8[3];
    int end;
} BStr;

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
