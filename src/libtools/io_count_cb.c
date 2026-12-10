typedef struct IoQ {
    int w0;
    int w4, w8;
    unsigned int f12;
} IoQ;

typedef struct IoH {
    int w0;
    int (*fn)(struct IoH *, int, unsigned int, unsigned int *);
    int w8[5];
    IoQ *q;
} IoH;

int io_count_cb(IoH *h, unsigned int n, unsigned int *out) __asm__("FUN_0001a3c8");

int io_count_cb(IoH *h, unsigned int n, unsigned int *out)
{
    int rc = 1;

    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else if (n == 0)
        rc = 2;
    else {
        rc = h->fn(h, h->q->w0, h->q->f12, out);
        if (h->q->f12 != *out)
            rc = 10;
        if (*out != 0)
            *out = *out / n;
        h->q->f12 = 0;
    }
    return rc;
}
