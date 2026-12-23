typedef struct IoBuf { char *base, *pos; int size; unsigned left; int w16; } IoBuf;
typedef struct Io { int w0[6]; int nl; IoBuf *buf; int w32[2]; int endian; unsigned csize; } Io;
extern int io_encode(Io *h, unsigned c, char *p) __asm__("FUN_0001a1a4");

int FUN_0001a6a0(Io *h, unsigned c, int *done)
{
    int rc = 0;
    unsigned n = 0;
    unsigned i;
    char tmp[4];

    if (h == 0)
        rc = 1;
    else {
        switch (h->csize) {
        default:
            rc = 10;
            break;
        case 0:
            n = 1;
            break;
        case 2:
            n = 4;
            break;
        case 1:
            n = 2;
            break;
        }
    }
    if (h == 0 || done == 0)
        rc = 2;
    else {
        *done = 1;
        if (c == '\n') {
            if (h->nl == 1) {
                if (h->buf->left + n > h->buf->size)
                    *done = 0;
                else {
                    rc = io_encode(h, '\r', tmp);
                    if (rc == 0) {
                        for (i = 0; i < n; i++) {
                            h->buf->base[h->buf->left] = tmp[i];
                            h->buf->left++;
                        }
                    }
                }
            } else if (h->nl == 0) {
                if (h->buf->left + n > h->buf->size)
                    *done = 0;
                else {
                    rc = io_encode(h, '\n', tmp);
                    if (rc == 0) {
                        for (i = 0; i < n; i++) {
                            h->buf->base[h->buf->left] = tmp[i];
                            h->buf->left++;
                        }
                    }
                }
            } else if (h->nl == 2) {
                if (h->buf->left + n * 2 > h->buf->size)
                    *done = 0;
                else {
                    rc = io_encode(h, '\r', tmp);
                    if (rc == 0) {
                        for (i = 0; i < n; i++) {
                            h->buf->base[h->buf->left] = tmp[i];
                            h->buf->left++;
                        }
                    }
                    if (rc == 0) {
                        rc = io_encode(h, '\n', tmp);
                        if (rc == 0) {
                            for (i = 0; i < n; i++) {
                                h->buf->base[h->buf->left] = tmp[i];
                                h->buf->left++;
                            }
                        }
                    }
                }
            }
        } else {
            if (h->buf->left + n > h->buf->size)
                *done = 0;
            else {
                rc = io_encode(h, c, tmp);
                if (rc == 0) {
                    for (i = 0; i < n; i++) {
                        h->buf->base[h->buf->left] = tmp[i];
                        h->buf->left++;
                        h->buf->pos++;
                    }
                }
            }
        }
    }
    return rc;
}
