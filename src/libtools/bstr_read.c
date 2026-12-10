typedef struct BStr {
    void *io;
    int closed;
    int w8;
    int base;
    int end;
    int pos;
} BStr;

extern int StarRec_BStrReadInt16(BStr *h, short *out);
extern int StarRec_BStrReadChar(BStr *h, char *out);
extern int StarRec_IoSeek(void *io, int off, int whence);

int StarRec_BStrStrLen(BStr *h, int *out)
{
    int rc = 1;
    short len;
    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else if (h->closed != 0)
        rc = 7;
    else {
        rc = StarRec_BStrReadInt16(h, &len);
        if (rc == 0) {
            if (StarRec_IoSeek(h->io, -2, 1) != 0)
                rc = 12;
            else {
                h->pos += 2;
                *out = len;
            }
        }
    }
    return rc;
}

int StarRec_BStrReadString8(BStr *h, char *buf)
{
    int rc;
    short len;
    if (h == 0)
        rc = 1;
    else if (h->closed != 0)
        rc = 7;
    else if (buf == 0)
        rc = 2;
    else {
        rc = StarRec_BStrReadInt16(h, &len);
        while ((len > 0) & (rc == 0)) {
            rc = StarRec_BStrReadChar(h, buf);
            if (rc == 0) {
                buf++;
                len--;
            }
        }
        *buf = 0;
    }
    return rc;
}

int StarRec_BStrReadString16(BStr *h, short *buf)
{
    int rc;
    short len;
    if (h == 0)
        rc = 1;
    else if (h->closed != 0)
        rc = 7;
    else if (buf == 0)
        rc = 2;
    else {
        rc = StarRec_BStrReadInt16(h, &len);
        while ((len > 0) & (rc == 0)) {
            rc = StarRec_BStrReadInt16(h, buf);
            if (rc == 0) {
                buf++;
                len--;
            }
        }
        *buf = 0;
    }
    return rc;
}
