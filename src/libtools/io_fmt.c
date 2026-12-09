typedef struct IoFmt {
    int w0[10];
    int flag;
    int mode;
} IoFmt;

int io_fmt_set(IoFmt *h, unsigned int kind) __asm__("FUN_0001a880");

int io_fmt_set(IoFmt *h, unsigned int kind)
{
    int rc = 0;
    if (h == 0)
        rc = 1;
    else {
        switch (kind) {
        case 0:
        case 5:
            h->mode = 0;
            break;
        case 4:
            h->mode = 1;
            h->flag = 0;
            break;
        case 3:
            h->mode = 1;
            h->flag = 1;
            break;
        case 2:
            h->mode = 2;
            h->flag = 0;
            break;
        case 1:
            h->mode = 2;
            h->flag = 1;
            break;
        default:
            rc = 8;
        }
    }
    return rc;
}
