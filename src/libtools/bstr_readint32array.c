typedef struct BStrX {
    void *io;
    int closed;
    int w8;
    int base;
    int end;
    int pos;
    int w24;
    int f28;
} BStrX;

extern int StarRec_BStrGetIntArrayInfo(BStrX *h, int *count, int *size, int *flag);
extern int StarRec_IoSeek(void *io, int off, int whence);
extern int StarRec_IoRead(void *io, void *p, int n, int *got);
extern int bstr_swap(void *h, void *buf, int n, int size) __asm__("FUN_00017ca4");

int StarRec_BStrReadInt32Array(BStrX *h, void *out)
{
    int rc = 1;
    int info[4];

    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else if (h->closed != 0)
        rc = 7;
    else {
        rc = StarRec_BStrGetIntArrayInfo(h, &info[0], &info[1], &info[2]);
        if (rc == 0) {
            if (info[1] != 4)
                rc = 9;
            else if (info[0] * 4 < 0)
                rc = 12;
            else if (StarRec_IoSeek(h->io, 6, 1) != 0)
                rc = 12;
            else {
                h->pos -= 6;
                if ((unsigned int)h->pos < (unsigned int)(info[0] * info[1]))
                    rc = 12;
                else if (StarRec_IoRead(h->io, out, info[0] * info[1], &info[3]) != 0)
                    rc = 12;
                else if (info[3] != info[0] * info[1])
                    rc = 12;
                else {
                    h->pos -= info[3];
                    if (info[2] != h->f28)
                        rc = bstr_swap(h, out, info[3], info[1]);
                }
            }
        }
    }
    return rc;
}
