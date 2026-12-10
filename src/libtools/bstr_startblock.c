typedef struct BStrS {
    void *io;
    int mode;
    int w8;
    int f12, f16, f20;
    int w24[5];
    void *list;
} BStrS;

typedef struct Chunk {
    int id;
    int pos;
    int len;
} Chunk;

extern int StarRec_IoTell(void *io, int *pos);
extern int StarRec_BStrWriteInt32(BStrS *h, unsigned v);
extern int StarRec_LL_addLast(void *l, void *p);
extern void *internStarRec_PAL_calloc(unsigned n, unsigned size);
extern void internStarRec_PAL_free(void *p);

int StarRec_BStrStartBlock(BStrS *h, unsigned id)
{
    int rc = 0;
    Chunk *p;
    int st;
    if (h == 0)
        rc = 1;
    else if (id == 0)
        rc = 2;
    else if (id == 0x24242424)
        rc = 2;
    else if (h->mode != 1)
        rc = 7;
    else if (h->f12 != 0)
        rc = 8;
    else {
        p = internStarRec_PAL_calloc(1, 12);
        if (p == 0)
            rc = 12;
        else {
            p->id = id;
            p->len = rc;
        }
        if (rc == 0)
            rc = StarRec_BStrWriteInt32(h, id);
        if ((rc == 0) & (p != 0)) {
            rc = 12;
            st = StarRec_IoTell(h->io, &h->f12);
            if (st == 0) {
                p->pos = h->f12;
                rc = StarRec_BStrWriteInt32(h, 0x424c454e);
                h->f16 = st;
                h->f20 = st;
                if (rc == 0) {
                    if (StarRec_LL_addLast(h->list, p) != 0)
                        rc = 12;
                }
            }
        }
        if ((rc != 0) & (p != 0))
            internStarRec_PAL_free(p);
    }
    return rc;
}
