typedef struct BStr {
    int w0;
    int closed;
    int w8[7];
    int length;
} BStr;

int StarRec_BStrGetFileLength(BStr *h, int *out)
{
    int rc = 0;
    int len;
    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else if (h->closed != 0)
        rc = 7;
    else {
        len = h->length;
        if (len < 0)
            rc = 11;
        else
            *out = len;
    }
    return rc;
}
