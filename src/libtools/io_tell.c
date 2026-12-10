typedef struct IoPos {
    int base;
    int cur;
    int w8;
    int mapped;
    int bad;
    int off;
} IoPos;

typedef struct IoTell {
    int w0[3];
    int (*tell)(struct IoTell *h, int *out);
    int w16[3];
    IoPos *buf;
} IoTell;

int StarRec_IoTell(IoTell *h, int *out)
{
    IoPos *b;
    int rc = 0;

    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else {
        b = h->buf;
        if (b != 0 && b->bad == 0 && b->mapped != 0)
            *out = b->off + (b->cur - b->base);
        else
            rc = h->tell(h, out);
    }
    return rc;
}
