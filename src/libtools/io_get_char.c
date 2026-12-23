typedef struct IoBuf {
    int w0;
    int pos;
    int size;
    unsigned int left;
} IoBuf;

typedef struct Io {
    int w0[7];
    IoBuf *buf;
    int w32[3];
    unsigned int csize;
} Io;

extern int io_take_char(Io *h, int *c) __asm__("FUN_0001a21c");
extern int io_fill_char(Io *h, int *c, unsigned int n) __asm__("FUN_0001a440");

int io_get_char(Io *h, int *c) __asm__("FUN_0001a5b0");

int io_get_char(Io *h, int *c)
{
    int rc = 0;
    int next = 0;
    unsigned int n = 0;

    if (h == 0)
        rc = 1;
    else if (c == 0)
        rc = 2;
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
    if (rc == 0) {
        if (h == 0) {
            rc = 1;
        } else if (c == 0) {
            rc = 2;
        } else if (h->buf->left >= n) {
            *c = rc;
            rc = io_take_char(h, c);
        } else {
            rc = io_fill_char(h, c, n);
        }
    }
    if (rc == 0 && c != 0) {
        if (h != 0 && *c == '\r') {
            *c = '\n';
            rc = io_fill_char(h, &next, n);
            if (rc == 0 && next != '\n') {
                h->buf->pos -= n;
                h->buf->left += n;
            }
        }
    }
    return rc;
}
