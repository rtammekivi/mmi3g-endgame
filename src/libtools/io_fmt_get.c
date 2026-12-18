typedef struct IoFormatG {
    int w0[5];
    int kind;
    int w24[4];
    int endian;
    unsigned int csize;
    unsigned int mode;
} IoFormatG;

int io_fmt_get(IoFormatG *h, int *out) __asm__("FUN_0001aa38");

int io_fmt_get(IoFormatG *h, int *out)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else {
        switch (h->csize) {
        case 1:
            if (h->endian == 0)
                *out = 4;
            else
                *out = 3;
            break;
        case 0:
            *out = 5;
            break;
        case 2:
            if (h->endian == 0)
                *out = 2;
            else
                *out = 1;
            break;
        default:
            break;
        }
    }
    return rc;
}
