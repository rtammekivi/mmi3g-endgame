typedef struct IoC {
    int w0[10];
    int endian;
    unsigned int size;
} IoC;

int io_put_char(IoC *h, unsigned int v, unsigned char *p) __asm__("FUN_0001a1a4");

int io_put_char(IoC *h, unsigned int v, unsigned char *p)
{
    int rc = 0;

    if (h == 0)
        rc = 1;
    else if (p == 0)
        rc = 2;
    else {
        switch (h->size) {
        case 2:
            if (h->endian == 1) {
                *p++ = v >> 24;
                *p++ = v >> 16;
                goto be;
            } else {
                *p++ = v;
                v >>= 8;
                *p++ = v;
                v >>= 8;
                goto le;
            }
        case 1:
            if (h->endian == 1) {
be:
                *p++ = v >> 8;
                *p = v;
            } else {
le:
                *p++ = v;
                v >>= 8;
                *p = v;
            }
            break;
        case 0:
            *p = v;
            break;
        default:
            rc = 10;
        }
    }
    return rc;
}
