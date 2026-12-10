typedef struct IoBuf {
    void *data;
    int w4;
    int size;
    int w12;
    int w16;
} IoBuf;

typedef struct Io {
    int w0[7];
    IoBuf *buf;
} Io;

extern void internStarRec_PAL_free(void *p);

int io_buf_free(Io *h) __asm__("FUN_0001ae9c");

int io_buf_free(Io *h)
{
    int rc = 0;
    if (h == 0)
        rc = 1;
    else if (h->buf != 0) {
        if (h->buf->data != 0)
            internStarRec_PAL_free(h->buf->data);
        internStarRec_PAL_free(h->buf);
        h->buf = (IoBuf *)rc;
    }
    return rc;
}
