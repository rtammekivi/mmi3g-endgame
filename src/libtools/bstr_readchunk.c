typedef struct BStrK {
    void *io;
    int closed;
    int w8;
    int f12, f16, f20;
    int w24[5];
    void *list;
} BStrK;

typedef struct Chunk {
    int id;
    int pos;
    int len;
} Chunk;

extern int StarRec_BStrReadInt32(BStrK *h, int *out);
extern int StarRec_IoSeek(void *io, int off, int whence);
extern int StarRec_LL_addLast(void *l, void *p);
extern void *internStarRec_PAL_calloc(unsigned n, unsigned size);
extern void internStarRec_PAL_free(void *p);

int bstr_read_chunk(BStrK *h, int want, int *outlen, int *found, int *cnt) __asm__("FUN_00017f70");

int bstr_read_chunk(BStrK *h, int want, int *outlen, int *found, int *cnt)
{
    int id = 0;
    int len = 0;
    int rc = 0;
    Chunk *p;
    if (h == 0)
        rc = 1;
    else if (want == 0)
        rc = 2;
    else if (outlen == 0)
        rc = 2;
    else if (found == 0)
        rc = 2;
    else if (cnt == 0)
        rc = 2;
    else if (h->closed != 0)
        rc = 7;
    else {
        *found = 0;
        rc = StarRec_BStrReadInt32(h, &id);
        *cnt += 4;
        if (rc == 0) {
            rc = StarRec_BStrReadInt32(h, &len);
            *cnt += 4;
            if (rc == 0) {
                p = internStarRec_PAL_calloc(1, 12);
                if (p == 0)
                    rc = 12;
                else {
                    if (id == want) {
                        *found = 1;
                        p->id = id;
                        p->pos = *cnt - 4;
                        p->len = len;
                        if (StarRec_LL_addLast(h->list, p) != 0)
                            rc = 12;
                        else {
                            h->f12 = *cnt - 4;
                            h->f20 = len;
                            h->f16 = len;
                            *outlen = len;
                        }
                    } else {
                        p->id = id;
                        p->pos = *cnt - 4;
                        p->len = len;
                        if (StarRec_IoSeek(h->io, len, 1) != 0)
                            rc = 12;
                        else if (StarRec_LL_addLast(h->list, p) != 0)
                            rc = 12;
                        else
                            *cnt += len;
                    }
                }
                if ((rc != 0) & (p != 0))
                    internStarRec_PAL_free(p);
            }
        }
    }
    return rc;
}
