typedef struct BStrH {
    void *io;
    int closed;
    int pos;
    int w12[5];
    char ver[3];
} BStrH;

extern int StarRec_BStrReadInt32(BStrH *h, int *out);
extern int StarRec_BStrReadChar(BStrH *h, char *out);
extern int StarRec_IoSeek(void *io, int off, int whence);
extern int StarRec_IoTell(void *io, int *pos);

int bstr_read_header(BStrH *h) __asm__("FUN_00017e58");

int bstr_read_header(BStrH *h)
{
    int rc = 0;
    int len = 0;
    int w = 0;
    char c[4];
    if (h == 0)
        rc = 1;
    else {
        rc = StarRec_BStrReadInt32(h, &len);
        if (rc == 0) {
            if (len > 3)
                rc = StarRec_BStrReadInt32(h, &w);
            else
                rc = 6;
        }
        if ((len == 8) & (rc == 0)) {
            rc = StarRec_BStrReadChar(h, &c[3]);
            if (rc == 0) {
                if (c[3] != 'V')
                    rc = 12;
                else if ((rc = StarRec_BStrReadChar(h, &c[1])) == 0 && (rc = StarRec_BStrReadChar(h, &c[0])) == 0
                         && (rc = StarRec_BStrReadChar(h, &c[2])) == 0) {
                    h->ver[0] = c[1];
                    h->ver[1] = c[0];
                    h->ver[2] = c[2];
                }
            }
        }
        if (rc == 0) {
            if (StarRec_IoSeek(h->io, len + 20, 0) != 0)
                rc = 12;
            else if (StarRec_IoTell(h->io, &h->pos) != 0)
                rc = 12;
        }
    }
    return rc;
}
