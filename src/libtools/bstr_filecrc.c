typedef struct BStr {
    void *io;
    int mode;
    int pos;
    int base;
    int end;
    int left;
    int w24;
    int endian;
    char ver[3];
    int total;
    int start;
    void *list;
    int crc;
    int scan;
} BStr;

typedef struct Block {
    int id;
    int pos;
    int len;
} Block;

extern int StarRec_IoSeek(void *io, int off, int whence);
extern int StarRec_IoTell(void *io, int *pos);
extern int StarRec_IoRead(void *io, void *buf, int n, int *got);
extern int crc32_update(int crc, const void *buf, int n) __asm__("FUN_00011d6c");

int bstr_file_crc(BStr *h, int *out) __asm__("FUN_00017990");
int bstr_file_crc(BStr *h, int *out)
{
    int crc = 0;
    int pos = 0;
    int rc = 0;
    int n = 0;
    char buf[1024];
    void *io;
    int st;

    if (h == 0)
        rc = 1;
    else if (out == 0 || h->io == 0)
        rc = 2;
    else {
        io = h->io;
        st = StarRec_IoTell(io, &pos);
        if (st == 0)
            st = StarRec_IoSeek(io, 0, 0);
        if (st != 0)
            rc = 12;
        else if (StarRec_IoRead(io, buf, 24, &n) == 0) {
            if (n == 24)
                crc = crc32_update(0, buf, 24);
            else
                rc = 12;
        }
        if (rc == 0) {
            st = StarRec_IoSeek(io, 4, 1);
            if (st != 0)
                rc = 12;
            else {
                do {
                    st = StarRec_IoRead(io, buf, 1024, &n);
                    if (st == 0 && n != 0)
                        crc = crc32_update(crc, buf, n);
                } while (n != 0);
            }
            if (st != 5 || StarRec_IoSeek(io, pos, 0) != 0)
                rc = 12;
            else
                *out = crc;
        }
    }
    return rc;
}
