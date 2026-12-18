typedef struct IoFormatG {
    int w0[5];
    int kind;
    int w24[4];
    int endian;
    unsigned int csize;
    unsigned int mode;
} IoFormatG;

extern int io_fmt_default(IoFormatG *h) __asm__("FUN_0001ab38");
extern int io_fmt_apply(IoFormatG *h, int v) __asm__("FUN_0001a8d4");
extern int io_fmt_get(IoFormatG *h, int *out) __asm__("FUN_0001aa38");
extern int io_fmt_set(IoFormatG *h, unsigned int kind) __asm__("FUN_0001a880");

int StarRec_IoFormatGet(IoFormatG *h, int *out)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else {
        switch (h->kind) {
        case 1:
            switch (h->mode) {
            case 1:
                *out = 0;
                break;
            case 0:
                rc = io_fmt_default(h);
                if (rc == 0) {
                    rc = io_fmt_apply(h, 1);
                    if (rc == 0) {
                        if (h->mode == 1)
                            *out = 0;
                        else
                            rc = io_fmt_get(h, out);
                    }
                }
                break;
            case 2:
                rc = io_fmt_get(h, out);
                break;
            default:
                *out = 0;
                rc = 4;
                break;
            }
            break;
        case 4:
            switch (h->mode) {
            case 3:
            case 4:
            case 5:
                rc = io_fmt_get(h, out);
                break;
            default:
                rc = 4;
                break;
            case 0:
                *out = 0;
                break;
            }
            break;
        default:
            rc = 4;
        }
    }
    return rc;
}

int StarRec_IoFormatSet(IoFormatG *h, unsigned int kind, int bom)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else if (kind - 1 > 4)
        rc = 2;
    else if (h->kind != 4)
        rc = 4;
    else {
        switch (h->mode) {
        case 0:
        case 1:
        case 3:
        case 4:
            rc = io_fmt_set(h, kind);
            if (rc == 0) {
                if (bom != 0)
                    h->mode = 4;
                else
                    h->mode = 3;
            }
            break;
        default:
            rc = 10;
            break;
        case 5:
            rc = 4;
            break;
        }
    }
    return rc;
}
