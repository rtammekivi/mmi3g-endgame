typedef struct IoBuf {
    int w0, w4;
    int size;
    int w12;
    int w16;
} IoBuf;

typedef struct Io {
    int w0[4];
    int (*fn)(void);
    int mode;
    int w24;
    IoBuf *buf;
    int flag;
} Io;

int StarRec_IoPtrGet(Io *h)
{
    int rc = 1;
    if (h != 0)
        rc = h->fn();
    return rc;
}

int StarRec_IoModeGet(Io *h, int *out)
{
    int rc = 0;
    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else
        *out = h->mode;
    return rc;
}

int StarRec_IoBufferSizeGet(Io *h, int *out)
{
    int rc = 0;
    int mode;
    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else {
        mode = h->mode;
        if (mode != 1 && mode != 4 && mode != 0)
            rc = 4;
        else
            *out = h->buf->size;
    }
    return rc;
}

int StarRec_IoBufferSizeSet(Io *h, int size)
{
    int rc = 0;
    IoBuf *b;
    if (h == 0)
        rc = 1;
    else {
        b = h->buf;
        if (b == 0)
            rc = 10;
        else if (((unsigned)(h->mode - 5) <= 1) | (h->mode == 3))
            rc = 4;
        else if (b->w16 == 0)
            rc = 10;
        else if (((size & 3) != 0) & (size <= 8))
            rc = 2;
        else {
            b->size = size;
            h->flag = 1;
        }
    }
    return rc;
}
