typedef struct BStr {
    int w0;
    int closed;
    int w8[4];
    int w24;
} BStr;

int StarRec_BStrGetVersion(BStr *h, int *out)
{
    int rc = 0;
    if (h == 0)
        rc = 1;
    else if (h->closed != 0)
        rc = 7;
    else if (out == 0)
        rc = 2;
    else
        *out = h->w24;
    return rc;
}
