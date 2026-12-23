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
extern int StarRec_BStrReadInt32(BStr *h, int *v);
extern int StarRec_BStrReadChar(BStr *h, char *c);
extern int StarRec_LL_addLast(void *list, Block *p);
extern void *internStarRec_PAL_calloc(int n, int size);
extern void internStarRec_PAL_free(void *p);
extern int bstr_file_crc(BStr *h, int *crc) __asm__("FUN_00017990") __attribute__((visibility("hidden")));
extern int bstr_header_crc(BStr *h, int version, int *crc) __asm__("FUN_00017bac") __attribute__((visibility("hidden")));
extern int bstr_list_crc(BStr *h, int *crc) __asm__("FUN_00017ac8") __attribute__((visibility("hidden")));

static inline int bstr_list_block(BStr *h, int *pos)
{
    int id = 0;
    int len = 0;
    int rc = 0;
    Block *p;

    if (h == 0)
        rc = 1;
    else if (h->mode != 0)
        rc = 7;
    else {
        rc = StarRec_BStrReadInt32(h, &id);
        *pos += 4;
        if (rc == 0) {
            rc = StarRec_BStrReadInt32(h, &len);
            *pos += 4;
            if (rc == 0) {
                p = internStarRec_PAL_calloc(1, 12);
                if (p == 0)
                    rc = 12;
                else {
                    p->id = id;
                    p->pos = *pos - 4;
                    p->len = len;
                    if (StarRec_IoSeek(h->io, len, 1) != 0)
                        rc = 12;
                    else if (StarRec_LL_addLast(h->list, p) != 0)
                        rc = 12;
                    else
                        *pos += len;
                }
                if ((rc != 0) & (p != 0))
                    internStarRec_PAL_free(p);
            }
        }
    }
    return rc;
}

int bstr_load_header(BStr *h, int check) __asm__("FUN_00018264");

int bstr_load_header(BStr *h, int check)
{
    int rc = 0;
    int size = 0;
    int stored = 0;
    int count = 0;
    int sum = 0;
    int crc = 0;
    int total = 0;
    char minor = '0';
    char none = '0';
    char major = '0';
    char patch = '0';
    char mark = '0';

    rc = 12;
    if (h != 0) {
        rc = StarRec_BStrReadInt32(h, &size);
        if (rc == 0) {
            if (size <= 3)
                rc = 6;
            if (rc == 0) {
                rc = StarRec_BStrReadInt32(h, &total);
                if (rc == 0)
                    rc = StarRec_BStrReadInt32(h, &sum);
            }
        }
        if (rc == 0 && check == 2) {
            rc = bstr_file_crc(h, &stored);
            if (sum != stored)
                rc = 6;
        }
        if (rc == 0) {
            none = 0;
            rc = StarRec_BStrReadChar(h, &mark);
            if (rc == 0) {
                if (mark != 'V')
                    rc = 11;
                else {
                    rc = StarRec_BStrReadChar(h, &major);
                    if (rc == 0) {
                        if (major != 1)
                            rc = 5;
                    }
                }
                if (rc == 0) {
                    rc = StarRec_BStrReadChar(h, &minor);
                    if (rc == 0) {
                        rc = StarRec_BStrReadChar(h, &patch);
                        if (rc == 0) {
                            h->ver[0] = major;
                            h->ver[1] = minor;
                            h->ver[2] = patch;
                            h->total = total;
                            if (minor > none)
                                rc = 5;
                            if (rc == 0) {
                                if (size > 12) {
                                    rc = StarRec_BStrReadInt32(h, &count);
                                    if (rc == 0 && check == 1) {
                                        {
                                            BStr *b = h;
                                            int end = 0;
                                            int pos;

                                            rc = 0;
                                            pos = 0;
                                            if (b == 0)
                                                rc = 1;
                                            else if (b->mode != 0)
                                                rc = 7;
                                            else if (b->scan == 1) {
                                                if (b->pos == 0)
                                                    b->pos = 36;
                                                if (StarRec_IoSeek(b->io, b->pos, 0) != 0)
                                                    rc = 12;
                                                if (rc == 0) {
                                                    pos = b->pos;
                                                    b->base = 0;
                                                    while (rc == 0)
                                                        rc = bstr_list_block(b, &pos);
                                                    if (b->scan == 1)
                                                        b->scan = 2;
                                                }
                                            }
                                            if ((rc != 0 && b != 0) && b->scan == 2) {
                                                if (StarRec_IoTell(b->io, &pos) != 0)
                                                    rc = 12;
                                                if (b->total <= -1) {
                                                    if (StarRec_IoSeek(b->io, 0, 2) != 0 || StarRec_IoTell(b->io, &end) != 0)
                                                        rc = 12;
                                                    else if (pos == end) {
                                                        rc = 0;
                                                        b->scan = 3;
                                                    }
                                                } else if (b->total == pos) {
                                                    rc = 0;
                                                    b->scan = 3;
                                                }
                                            }
                                        }
                                        if (rc == 0) {
                                            if ((h->ver[0] == 1 && h->ver[1] == 0 && h->ver[2] == 3) || (h->ver[0] == 1 && h->ver[1] == 0 && h->ver[2] == 4)) {
                                                if (bstr_header_crc(h, h->w24, &crc) != 0)
                                                    rc = 12;
                                            } else {
                                                if (bstr_header_crc(h, h->start, &crc) != 0)
                                                    rc = 12;
                                            }
                                            if (rc == 0) {
                                                rc = bstr_list_crc(h, &crc);
                                                if (rc == 0) {
                                                    if (count != crc)
                                                        rc = 6;
                                                }
                                            }
                                        }
                                    }
                                } else if (check == 1) {
                                    rc = bstr_file_crc(h, &stored);
                                    if (sum != stored)
                                        rc = 6;
                                }
                                if (rc == 0) {
                                    if (StarRec_IoSeek(h->io, size + 20, 0) != 0 || StarRec_IoTell(h->io, &h->pos) != 0)
                                        rc = 12;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return rc;
}
