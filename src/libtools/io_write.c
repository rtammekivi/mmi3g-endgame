typedef struct IoWBuf {
    int w0, w4, w8, w12, w16;
} IoWBuf;

typedef struct IoW {
    int w0;
    int (*fn)(struct IoW *h, void *s, unsigned int n, unsigned int *out);
    int w8[3];
    int kind;
    int w24;
    IoWBuf *b;
    int w32[3];
    unsigned int csize;
} IoW;

extern int io_fmt_sync(IoW *h) __asm__("FUN_0001aa90");
extern int io_hdr_write(IoW *h) __asm__("FUN_0001ab94");
extern int io_fmt_default(IoW *h) __asm__("FUN_0001ab38");
extern int io_put_char(IoW *h, unsigned int c, int *full) __asm__("FUN_0001a6a0");
extern int io_count_cb(IoW *h, unsigned int n, unsigned int *out) __asm__("FUN_0001a3c8");

int StarRec_IoWrite(IoW *h, char *s, unsigned int n, unsigned int *out)
{
    int rc = 0;
    int full = 0;
    unsigned int total = 0;
    unsigned int got = 0;
    unsigned int i;
    unsigned int c;

    if (h == 0)
        rc = 1;
    else if (s == 0)
        rc = 2;
    else if (n == 0)
        rc = 2;
    else if (out == 0)
        rc = 2;
    else if (h->csize != 0)
        rc = 8;
    else {
        switch (h->kind) {
        case 4:
            rc = io_fmt_sync(h);
            if (rc == 0)
                rc = io_hdr_write(h);
            if (rc == 0 && h->b->w16 != 0)
                rc = io_fmt_default(h);
            if (rc == 0) {
                i = 0;
                do {
                    c = s[i];
                    rc = io_put_char(h, c, &full);
                    if (rc == 0) {
                        if (full != 1) {
                            rc = io_count_cb(h, 1, &got);
                            total += got;
                            if (rc == 0) {
                                rc = io_put_char(h, c, &full);
                                if (rc == 0)
                                    i++;
                            } else
                                *out = total;
                        } else
                            i++;
                    }
                } while ((n > i) & (rc == 0));
                if (rc == 0 && h->b->w12 != 0) {
                    rc = io_count_cb(h, 1, &got);
                    total += got;
                    if (rc != 0)
                        *out = total;
                    else
                        *out = i;
                }
            }
            break;
        case 3:
        case 5:
        case 6:
            rc = h->fn(h, s, n, out);
            break;
        default:
            rc = 4;
        }
    }
    return rc;
}

int StarRec_IoWriteUTF16(IoW *h, unsigned short *s, unsigned int n, unsigned int *out)
{
    int rc = 0;
    int full = 0;
    unsigned int got = 0;
    unsigned int total = 0;
    unsigned int i;
    unsigned int c;

    if (h == 0)
        rc = 1;
    else if (s == 0)
        rc = 2;
    else if (n == 0)
        rc = 2;
    else if (out == 0)
        rc = 2;
    else if (h->kind != 4)
        rc = 4;
    else if (h->csize != 1)
        rc = 8;
    else {
        rc = io_fmt_sync(h);
        if (rc == 0)
            rc = io_hdr_write(h);
        if (rc == 0 && h->b->w16 != 0)
            rc = io_fmt_default(h);
        if (rc == 0) {
            i = 0;
            do {
                c = s[i];
                rc = io_put_char(h, c, &full);
                if (rc == 0) {
                    if (full != 1) {
                        rc = io_count_cb(h, 2, &got);
                        total += got;
                        if (rc == 0) {
                            rc = io_put_char(h, c, &full);
                            if (rc == 0)
                                i++;
                        } else
                            *out = total;
                    } else
                        i++;
                }
            } while ((n > i) & (rc == 0));
            if (rc == 0 && h->b->w12 != 0) {
                rc = io_count_cb(h, 2, &got);
                total += got;
                if (rc != 0)
                    *out = total;
                else
                    *out = i;
            }
        }
    }
    return rc;
}

int StarRec_IoWriteUTF32(IoW *h, unsigned int *s, unsigned int n, unsigned int *out)
{
    int rc = 0;
    int full = 0;
    unsigned int got = 0;
    unsigned int total = 0;
    unsigned int i;
    unsigned int c;

    if (h == 0)
        rc = 1;
    else if (s == 0)
        rc = 2;
    else if (n == 0)
        rc = 2;
    else if (out == 0)
        rc = 2;
    else if (h->kind != 4)
        rc = 4;
    else if (h->csize != 2)
        rc = 8;
    else {
        rc = io_fmt_sync(h);
        if (rc == 0)
            rc = io_hdr_write(h);
        if (rc == 0 && h->b->w16 != 0)
            rc = io_fmt_default(h);
        if (rc == 0) {
            i = 0;
            do {
                c = s[i];
                rc = io_put_char(h, c, &full);
                if (rc == 0) {
                    if (full != 1) {
                        rc = io_count_cb(h, 4, &got);
                        total += got;
                        if (rc == 0) {
                            rc = io_put_char(h, c, &full);
                            if (rc == 0)
                                i++;
                        } else
                            *out = total;
                    } else
                        i++;
                }
            } while ((n > i) & (rc == 0));
            if (rc == 0 && h->b->w12 != 0) {
                rc = io_count_cb(h, 4, &got);
                total += got;
                if (rc != 0)
                    *out = total;
                else
                    *out = i;
            }
        }
    }
    return rc;
}
