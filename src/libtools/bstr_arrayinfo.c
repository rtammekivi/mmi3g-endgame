typedef struct BStrI {
    void *io;
    int closed;
    int w8;
    int base;
    int end;
    int pos;
} BStrI;

extern int StarRec_BStrReadInt32(BStrI *h, int *out);
extern int StarRec_BStrReadChar(BStrI *h, char *out);
extern int StarRec_IoSeek(void *io, int off, int whence);

int StarRec_BStrGetIntArrayInfo(BStrI *h, int *count, int *size, int *flag)
{
    int rc = 1;
    char a;
    char b;
    int n;

    if (h == 0)
        rc = 1;
    else if (count == 0)
        rc = 2;
    else if (size == 0)
        rc = 2;
    else if (flag == 0)
        rc = 2;
    else if (h->closed != 0)
        rc = 7;
    else {
        rc = StarRec_BStrReadInt32(h, &n);
        if (rc == 0) {
            rc = StarRec_BStrReadChar(h, &a);
            if (rc == 0) {
                rc = StarRec_BStrReadChar(h, &b);
                if (rc == 0) {
                    if (StarRec_IoSeek(h->io, -6, 1) != 0)
                        rc = 12;
                    else {
                        h->pos += 6;
                        *count = n;
                        *size = a;
                        *flag = b;
                    }
                }
            }
        }
    }
    return rc;
}
