typedef struct B { int w0, w4, size, w12, w16; } B;
typedef struct Io {
    void *f0, *f4;
    int (*seek)(struct Io *h, int off, int whence);
    int (*tell)(struct Io *h, int *pos);
    int w16;
    int mode;
    int w24;
    B *buf;
    int w32[4];
    int fmt;
    int start;
} Io;

extern int io_fmt_apply(Io *h, int v) __asm__("FUN_0001a8d4");

int StarRec_IoSeek(Io *h, int off, int whence)
{
    int rc = 0;
    int pos = 0;
    if (h == 0)
        rc = 1;
    else {
        if (h->fmt == 0 && h->mode == 1) {
            rc = io_fmt_apply(h, 0);
            if (rc == 0)
                rc = h->seek(h, off, whence);
        } else if (h->buf != 0 && h->buf->w16 == 0 && h->buf->w12 != 0 && whence == 1) {
            pos = off - h->buf->w12;
            rc = h->seek(h, pos, whence);
        } else
            rc = h->seek(h, off, whence);
    }
    if (rc == 0 && h != 0) {
        if (h->mode == 1 && h->fmt == 2) {
            rc = h->tell(h, &pos);
            if (rc == 0 && pos < h->start)
                rc = h->seek(h, h->start, 0);
        }
    }
    if (h != 0 && h->buf != 0) {
        h->buf->w4 = h->buf->w0;
        h->buf->w12 = 0;
    }
    return rc;
}
