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
extern int StarRec_IoTell(void *io, int *pos);
extern int StarRec_BStrWriteInt32(BStr *h, int v);
extern int StarRec_LL_isEmpty(void *list, int *empty);
extern int StarRec_LL_getFirst(void *list, Block **p);
extern int StarRec_LL_getNext(void *list, Block **p);
extern int StarRec_LL_deInit(void **list);
extern void internStarRec_PAL_free(void *p);
extern int bstr_crc(BStr *h, int n, int *crc) __asm__("FUN_00017bac");
extern int bstr_crc_list(BStr *h, int *crc) __asm__("FUN_00017ac8");
extern int bstr_block_count(BStr *h, int *n) __asm__("FUN_00017990");

int StarRec_BStrClose(BStr **hp)
{
    int rc = 0;
    int n = 0;
    int crc = 0;
    Block *p = 0;
    int empty = 0;
    int r;
    int st;

    if (hp == 0 || *hp == 0)
        rc = 1;
    else {
        switch ((*hp)->mode) {
        case 1:
            if ((*hp)->scan != 0)
                (*hp)->scan = 3;
            (*hp)->base = 0;
            st = StarRec_BStrWriteInt32(*hp, 0);
            if (st == 0) {
                st = 12;
                if (StarRec_IoTell((*hp)->io, &(*hp)->total) == 0) {
                    if (StarRec_IoSeek((*hp)->io, 20, 0) == 0)
                        st = StarRec_BStrWriteInt32(*hp, (*hp)->total);
                }
                if (st == 0) {
                    if ((*hp)->crc == 1) {
                        st = 12;
                        if (StarRec_IoSeek((*hp)->io, 32, 0) == 0) {
                            if (bstr_crc(*hp, (*hp)->start, &crc) == 0) {
                                st = bstr_crc_list(*hp, &crc);
                                if (st == 0)
                                    st = StarRec_BStrWriteInt32(*hp, crc);
                            }
                        }
                    }
                    if (st == 0) {
                        st = 12;
                        if (StarRec_IoSeek((*hp)->io, 24, 0) == 0) {
                            st = bstr_block_count(*hp, &n);
                            if (st == 0)
                                st = StarRec_BStrWriteInt32(*hp, n);
                        }
                    }
                }
            }
            rc = st;
            if ((*hp)->list != 0) {
                if (StarRec_LL_isEmpty((*hp)->list, &empty) != 0)
                    rc = 12;
                else if (empty == 0) {
                    if (StarRec_LL_getFirst((*hp)->list, &p) != 0)
                        rc = 12;
                    else {
                        while (p != 0) {
                            internStarRec_PAL_free(p);
                            p = 0;
                            r = StarRec_LL_getNext((*hp)->list, &p);
                            if (r != 0 && r != 3) {
                                rc = 12;
                                p = 0;
                            }
                        }
                    }
                }
                if (StarRec_LL_deInit(&(*hp)->list) != 0)
                    rc = 12;
            }
            internStarRec_PAL_free(*hp);
            *hp = 0;
            break;
        case 0:
            if ((*hp)->list != 0) {
                if (StarRec_LL_isEmpty((*hp)->list, &empty) != 0)
                    rc = 12;
                else if (empty == 0) {
                    if (StarRec_LL_getFirst((*hp)->list, &p) != 0)
                        rc = 12;
                    else {
                        while (p != 0) {
                            internStarRec_PAL_free(p);
                            p = 0;
                            r = StarRec_LL_getNext((*hp)->list, &p);
                            if (r != 0 && r != 3) {
                                rc = 12;
                                p = 0;
                            }
                        }
                    }
                }
                if (StarRec_LL_deInit(&(*hp)->list) != 0)
                    rc = 12;
            }
            internStarRec_PAL_free(*hp);
            *hp = 0;
            break;
        default:
            internStarRec_PAL_free(*hp);
            *hp = 0;
            break;
        }
    }
    return rc;
}
