typedef struct IoFormat {
    int w0[5];
    int kind;
    int w24[4];
    int endian;
    int csize;
    int mode;
} IoFormat;

int StarRec_IoFormatSetEndianess(IoFormat *h, int v)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else if (h->kind != 4)
        rc = 4;
    else {
        switch (h->mode) {
        case 0:
        case 1:
            h->endian = v;
            h->mode = 3;
            break;
        case 3:
        case 4:
            h->endian = v;
            break;
        default:
            rc = 10;
            break;
        case 5:
            rc = 4;
        }
    }
    return rc;
}
