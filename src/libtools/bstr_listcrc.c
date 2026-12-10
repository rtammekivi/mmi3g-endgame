typedef struct BStrL {
    int w0[11];
    void *list;
    int w48;
    int mode;
} BStrL;

extern unsigned crc32_update(unsigned crc, const void *buf, unsigned len) __asm__("FUN_00011d6c");
extern int StarRec_LL_isEmpty(void *l, int *out);
extern int StarRec_LL_getFirst(void *l, char **out);
extern int StarRec_LL_getNext(void *l, char **out);

int bstr_list_crc(BStrL *h, unsigned *out) __asm__("FUN_00017ac8");

int bstr_list_crc(BStrL *h, unsigned *out)
{
    int rc = 0;
    char *node = 0;
    int empty = 1;
    unsigned crc;
    int r;
    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else if (h->mode != 3)
        rc = 12;
    else {
        crc = *out;
        if (StarRec_LL_isEmpty(h->list, &empty) != 0)
            rc = 12;
        else if (empty == 0) {
            if (StarRec_LL_getFirst(h->list, &node) != 0)
                rc = 12;
            while ((node != 0) & (rc == 0)) {
                crc = crc32_update(crc, node, 4);
                crc = crc32_update(crc, node + 8, 4);
                r = StarRec_LL_getNext(h->list, &node);
                if (r != 0) {
                    if (r == 3)
                        node = 0;
                    else
                        rc = 12;
                }
            }
        }
        if (rc == 0)
            *out = crc;
    }
    return rc;
}
