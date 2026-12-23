typedef struct BStr {
    void *io;
    int mode;
    int pos;
    int base;
    int end;
    int left;
    int w24;
    int endian;
    int w32;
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

extern int StarRec_LL_getFirst(void *list, Block **p);
extern int StarRec_LL_getNext(void *list, Block **p);
extern int StarRec_IoSeek(void *io, int off, int whence);
extern int bstr_scan_block(BStr *h, int id, int *len) __asm__("FUN_000180b4");

static inline int bstr_find_listed(BStr *h, int id, int *len)
{
    int rc = 0;
    int found = 0;
    Block *p = 0;
    int r;

    if (h->scan == 1)
        rc = 8;
    else {
        if (StarRec_LL_getFirst(h->list, &p) != 0)
            rc = 12;
        while (p != 0 && rc == 0) {
            if (p->id == id) {
                h->base = p->pos;
                h->left = p->len;
                h->end = p->len;
                *len = p->len;
                if (StarRec_IoSeek(h->io, p->pos + 4, 0) != 0)
                    rc = 12;
                else
                    found = 1;
            } else {
                r = StarRec_LL_getNext(h->list, &p);
                if (r != 0) {
                    if (r == 3)
                        p = 0;
                    else
                        rc = 12;
                }
            }
            if (found != 0)
                break;
        }
        if (rc == 0 && found != 1)
            rc = 8;
    }
    return rc;
}

int StarRec_BStrFindBlock(BStr *h, int id, int *len)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else if (id == 0)
        rc = 2;
    else if (len == 0)
        rc = 2;
    else if (h->mode != 0)
        rc = 7;
    else if (h->scan == 2 || h->scan == 3) {
        rc = bstr_find_listed(h, id, len);
        if (rc == 8 && h->scan == 2)
            rc = bstr_scan_block(h, id, len);
    } else if (h->scan == 1)
        rc = bstr_scan_block(h, id, len);
    else
        rc = 12;
    return rc;
}
