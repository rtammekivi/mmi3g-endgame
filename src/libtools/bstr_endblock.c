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

extern int StarRec_IoSeek(void *io, int off, int whence);
extern int StarRec_BStrWriteInt32(BStr *h, int v);
extern int StarRec_LL_getCurrent(void *list, Block **p);

int StarRec_BStrEndBlock(BStr *h)
{
    int rc = 0;
    int fixed = 1;
    Block *p = 0;
    int r;

    if (h == 0)
        rc = 1;
    else if (h->mode != 1)
        rc = 7;
    else if (StarRec_IoSeek(h->io, h->base, 0) != 0)
        rc = 12;
    else {
        fixed = 1;
        if (h->left > 0)
            fixed = 0;
    }
    if (rc == 0 && h != 0) {
        rc = StarRec_BStrWriteInt32(h, h->end);
        if (rc == 0) {
            if (StarRec_IoSeek(h->io, 0, 2) != 0)
                rc = 12;
            if (rc == 0) {
                if (fixed == 1)
                    h->end -= 4;
                r = StarRec_LL_getCurrent(h->list, &p);
                if (p == 0 || r != 0)
                    rc = 12;
                else
                    p->len = h->end;
                h->base = 0;
                h->end = 0;
                h->left = 0;
            }
        }
    }
    return rc;
}
