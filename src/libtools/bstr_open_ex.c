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
extern int StarRec_BStrWriteInt32(BStr *h, int v);
extern int StarRec_BStrWriteChar(BStr *h, int c);
extern int StarRec_BStrReadInt32(BStr *h, int *v);
extern int StarRec_LL_init(void **list);
extern int StarRec_LL_deInit(void **list);
extern int StarRec_PAL_GetEndianess(void);
extern void *internStarRec_PAL_calloc(int n, int size);
extern void internStarRec_PAL_free(void *p);
extern int bstr_read_info(BStr *h) __asm__("FUN_00017e58");
extern int bstr_read_header(BStr *h, int check) __asm__("FUN_00018264");

int StarRec_BStrOpenEx(BStr **out, void *io, int mode, int id, int version, unsigned int check)
{
    
    int rc = 0;
    int tag = 0;
    int v = 0;
    int created = 0;
    BStr *h;

    if (out == 0)
        rc = 2;
    else if (io == 0)
        rc = 2;
    else if (check > 2)
        rc = 2;
    else {
        *out = internStarRec_PAL_calloc(1, 56);
        if (*out == 0)
            rc = 12;
        else {
            created = 1;
            h = *out;
            h->total = -1;
            h->ver[0] = 'X';
            h->ver[1] = 'X';
            h->ver[2] = 'X';
            h->base = 0;
            h->left = 0;
            h->end = 0;
            h->scan = 0;
            h->start = id;
            h->crc = 1;
            h->list = 0;
            h->endian = 0;
            if (StarRec_LL_init(&h->list) != 0)
                rc = 12;
            else
                h->scan = 1;
            if (StarRec_PAL_GetEndianess() == 0)
                h->endian = 1;
            if (rc == 0) {
                switch (mode) {
                case 1:
                    h->io = io;
                    h->mode = mode;
                    h->w24 = version;
                    rc = StarRec_BStrWriteInt32(h, 0x42535452);
                    if (rc == 0) {
                        rc = StarRec_BStrWriteInt32(h, id);
                        if (rc == 0) {
                            rc = StarRec_BStrWriteInt32(h, version);
                            if (rc == 0) {
                                rc = StarRec_BStrWriteInt32(h, 0x24242424);
                                if (rc == 0) {
                                    rc = StarRec_BStrWriteInt32(h, 16);
                                    if (rc == 0) {
                                        rc = StarRec_BStrWriteInt32(h, 0x464c454e);
                                        if (rc == 0) {
                                            rc = StarRec_BStrWriteInt32(h, 0x43524343);
                                            if (rc == 0) {
                                                rc = StarRec_BStrWriteChar(h, 'V');
                                                if (rc == 0) {
                                                    rc = StarRec_BStrWriteChar(h, 1);
                                                    if (rc == 0) {
                                                        rc = StarRec_BStrWriteChar(h, 0);
                                                        if (rc == 0) {
                                                            rc = StarRec_BStrWriteChar(h, 6);
                                                            if (rc == 0) {
                                                                rc = StarRec_BStrWriteInt32(h, 0x43524343);
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    break;
                case 0:
                    h->io = io;
                    h->mode = mode;
                    h->left = 0;
                    h->base = 0;
                    rc = StarRec_BStrReadInt32(h, &tag);
                    if (rc == 0) {
                        if (tag != 0x42535452)
                            rc = 3;
                        else {
                            rc = StarRec_BStrReadInt32(h, &v);
                            if (rc == 0) {
                                if (v != id)
                                    rc = 4;
                                else {
                                    rc = StarRec_BStrReadInt32(h, &h->w24);
                                    if (rc == 0) {
                                        if (h->w24 > version)
                                            rc = 5;
                                        else {
                                            rc = StarRec_BStrReadInt32(h, &tag);
                                            if (rc == 0) {
                                                if (tag == 0x23232323)
                                                    rc = bstr_read_info(h);
                                                else if (tag == 0x24242424)
                                                    rc = bstr_read_header(h, check);
                                                else if (StarRec_IoSeek(h->io, -4, 1) != 0 || StarRec_IoTell(h->io, &h->pos) != 0)
                                                    rc = 12;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    h->left = 0;
                    h->scan = 1;
                    break;
                default:
                    rc = 7;
                    break;
                }
            }
        }
    }
    if (rc != 0 && (created != 0 && out != 0)) {
        if ((*out)->list != 0) {
            if (StarRec_LL_deInit(&(*out)->list) != 0)
                rc = 12;
        }
        internStarRec_PAL_free(*out);
        *out = 0;
    }
    return rc;
}
