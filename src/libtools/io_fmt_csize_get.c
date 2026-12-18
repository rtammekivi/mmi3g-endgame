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

int StarRec_IoFormatGetCharSize(IoFormatG *h, int *out)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else {
        switch (h->kind) {
        case 4:
            *out = h->csize;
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
                *out = h->csize;
                break;
            case 1:
            case 2:
                *out = h->csize;
                break;
            default:
                rc = 4;
                *out = h->csize;
            }
        }
    }
    return rc;
}

int StarRec_IoFormatWriteBOM(IoFormatG *h, int v)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else {
        switch (h->kind) {
        case 1:
            rc = 4;
            break;
        case 4:
            switch (h->mode) {
            case 0:
            case 1:
            case 3:
            case 4:
                if (v == 1)
                    h->mode = 4;
                else
                    h->mode = 3;
                break;
            default:
                rc = 10;
                break;
            case 5:
                rc = 4;
            }
            break;
        default:
            rc = 4;
        }
    }
    return rc;
}

int StarRec_IoFormatHaveBOM(IoFormatG *h, int *out)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else {
        switch (h->kind) {
        default:
            rc = 4;
            break;
        case 1:
            switch (h->mode) {
            case 1:
                *out = 0;
                break;
            case 0:
                rc = io_fmt_default(h);
                if (rc == 0)
                    rc = io_fmt_apply(h, 1);
                if (h->mode == 2)
                    *out = 1;
                else
                    *out = 0;
                break;
            case 2:
                *out = 1;
                break;
            default:
                rc = 4;
                *out = 0;
            }
            break;
        case 4:
            switch (h->mode) {
            case 0:
            case 1:
            case 3:
                *out = 0;
                break;
            case 4:
            case 5:
                *out = 1;
                break;
            default:
                rc = 10;
            }
        }
    }
    return rc;
}
