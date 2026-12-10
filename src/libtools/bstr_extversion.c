typedef struct BStr {
    int w0;
    int err;
    int w8[6];
    char ver[3];
} BStr;

int StarRec_BStrGetExtendedVersion(BStr *h, char *a, char *b, char *c)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else if (a == 0 || b == 0 || c == 0)
        rc = 2;
    else if (h->err != 0)
        rc = 7;
    else if (h->ver[0] == 'X' || h->ver[1] == 'X' || h->ver[2] == 'X')
        rc = 11;
    else {
        *a = h->ver[0];
        *b = h->ver[1];
        *c = h->ver[2];
    }
    return rc;
}
