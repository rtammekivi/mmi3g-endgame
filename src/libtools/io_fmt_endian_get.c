typedef struct IoFormatG {
    int w0[5];
    int kind;
    int w24[4];
    int endian;
    int csize;
    unsigned int mode;
} IoFormatG;

extern int io_fmt_default(IoFormatG *h) __asm__("FUN_0001ab38");
extern int io_fmt_apply(IoFormatG *h, int v) __asm__("FUN_0001a8d4");

int StarRec_IoFormatGetEndianess(IoFormatG *h, int *out)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else {
        switch (h->kind) {
        case 4:
            *out = h->endian;
            break;
        default:
            rc = 4;
            break;
        case 1:
            switch (h->mode) {
            case 0:
                rc = io_fmt_default(h);
                if (rc == 0)
                    rc = io_fmt_apply(h, 1);
                *out = h->endian;
                break;
            case 1:
            case 2:
                *out = h->endian;
                break;
            default:
                rc = 4;
                *out = h->endian;
            }
        }
    }
    return rc;
}
