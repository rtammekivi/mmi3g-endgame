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
extern int StarRec_LL_getLast(void *list, Block **p);
extern int bstr_read_chunk(BStr *h, int id, int *len, int *done, int *pos) __asm__("FUN_00017f70");

int bstr_scan_block(BStr *h, int id, int *len) __asm__("FUN_000180b4");
int bstr_scan_block(BStr *h, int id, int *len)
{
    int end = 0;
    int rc = 0;
    unsigned int done = 0;
    Block *p = 0;
    int pos = 0;

    if (h == 0)
        rc = 1;
    else if (id == 0)
        rc = 2;
    else if (len == 0)
        rc = 2;
    else if (h->mode != 0)
        rc = 7;
    else if (h->scan == 1) {
        if (StarRec_IoSeek(h->io, h->pos, 0) != 0)
            rc = 12;
        else {
            pos = h->pos;
            h->base = 0;
            while (done == 0 && rc == 0)
                rc = bstr_read_chunk(h, id, len, &done, &pos);
            if (h->scan == 1)
                h->scan = 2;
        }
    } else {
        if (StarRec_LL_getLast(h->list, &p) != 0 || StarRec_IoSeek(h->io, p->pos + p->len + 4, 0) != 0)
            rc = 12;
        if (rc == 0 && h->scan == 2) {
            pos = p->pos + p->len + 4;
            h->base = 0;
            while (done == 0 && rc == 0)
                rc = bstr_read_chunk(h, id, len, &done, &pos);
        }
    }
    if ((done == 0 && rc != 0) && h != 0) {
        if (h->scan == 2) {
            if (StarRec_IoTell(h->io, &pos) != 0)
                rc = 12;
            if (h->total <= -1) {
                if (StarRec_IoSeek(h->io, 0, 2) != 0 || StarRec_IoTell(h->io, &end) != 0)
                    rc = 12;
                else if (pos == end) {
                    rc = 8;
                    h->scan = 3;
                }
            } else if (h->total == pos) {
                rc = 8;
                    h->scan = 3;
            }
        } else
            rc = 8;
    }
    return rc;
}
