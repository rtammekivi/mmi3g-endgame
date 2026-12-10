typedef struct BStrQ {
    void *io;
    int closed;
    int w8;
    int base;
    int end;
    int pos;
    int w24;
    int f28;
} BStrQ;

extern int StarRec_BStrGetIntArrayInfo(BStrQ *h, int *count, int *size, int *flag);
extern int StarRec_IoSeek(void *io, int off, int whence);
extern int StarRec_IoPtrGet(void *io, void *out);

int StarRec_BStrGetInt16ArrayPtr(BStrQ *h, void *out)
{
    int rc = 1;
    int info[3];

    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else if (h->closed != 0)
        rc = 7;
    else {
        rc = StarRec_BStrGetIntArrayInfo(h, &info[0], &info[1], &info[2]);
        if (rc == 0) {
            if (info[1] != 2)
                rc = 9;
            else if (info[0] * 2 < 0)
                rc = 12;
            else if (h->f28 != info[2])
                rc = 10;
            else if (StarRec_IoSeek(h->io, 6, 1) != 0)
                rc = 12;
            else {
                h->pos -= 6;
                if (StarRec_IoPtrGet(h->io, out) != 0)
                    rc = 12;
                else if ((unsigned int)h->pos < (unsigned int)(info[1] * info[0]))
                    rc = 12;
                else if (StarRec_IoSeek(h->io, info[1] * info[0], 1) != 0)
                    rc = 12;
                else
                    h->pos -= info[1] * info[0];
            }
        }
    }
    return rc;
}
