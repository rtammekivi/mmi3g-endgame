typedef struct IoBuf { char *base, *pos; int size; unsigned left; int w16; } IoBuf;
typedef struct IoState { int p[15]; int w60; } IoState;
typedef struct Io {
    int (*read)(struct Io *h, char *p, unsigned n, unsigned *out);
    int w4[4];
    int mode;
    int w24;
    IoBuf *buf;
    int buffered;
    int w36[2];
    int csize;
    int fmt;
    int w52[18];
    IoState x;
} Io;
extern int io_fmt_default(Io *h) __asm__("FUN_0001ab38");
extern int io_fmt_apply(Io *h, int v) __asm__("FUN_0001a8d4");
extern int io_get_char(Io *h, int *c) __asm__("FUN_0001a5b0");
extern int io_read(Io *h, char *p, int n, unsigned *got) __asm__("FUN_0001a2f4");

int StarRec_IoRead(Io *h, char *buf, unsigned n, unsigned *out)
{
    int rc = 0;
    unsigned i;
    int done = 0;
    unsigned got = 0;

    if (h == 0)
        rc = 1;
    else if (buf == 0)
        rc = 2;
    else if (n == 0)
        rc = 2;
    else if (out == 0)
        rc = 2;
    else {
        switch (h->mode) {
        case 1:
            if (h->buf->w16 != 0)
                rc = io_fmt_default(h);
            if (rc == 0) {
                if (h->fmt == 0)
                    rc = io_fmt_apply(h, 1);
                if (rc == 0) {
                    if (h->csize == 0) {
                        i = 0;
                        do {
                            if (h->buf->left == 0)
                                rc = io_read(h, h->buf->base, h->buf->size, &got);
                            if (h->buf->left != 0 && rc == 5)
                                rc = 0;
                            if (rc != 0) {
                                if (rc == 5 && i != 0) {
                                    done = 1;
                                    rc = 0;
                                }
                            } else {
                                char c = *h->buf->pos;

                                if (c == '\r') {
                                    buf[i] = '\n';
                                    i++;
                                    h->buf->pos++;
                                    h->buf->left--;
                                    if (h->buf->left == 0) {
                                        rc = io_read(h, h->buf->base, h->buf->size, &got);
                                        if (rc == 5)
                                            rc = 0;
                                    }
                                    if (h->buf->left != 0) {
                                        if (*h->buf->pos == '\n') {
                                            h->buf->pos++;
                                            h->buf->left--;
                                        }
                                    }
                                } else {
                                    buf[i] = c;
                                    i++;
                                    h->buf->pos++;
                                    h->buf->left--;
                                }
                            }
                        } while (n > i && !done && rc == 0);
                        *out = i;
                        if (h->x.w60 == 0)
                            h->x.w60 = 3;
                    } else {
                        rc = 8;
                    }
                }
            }
            break;
        case 0:
            if (h->buffered == 1) {
                if (h->buf->w16 != 0)
                    rc = io_fmt_default(h);
                if (rc == 0) {
                    i = 0;
                    do {
                            if (h->buf->left == 0)
                                rc = io_read(h, h->buf->base, h->buf->size, &got);
                            if (h->buf->left != 0 && rc == 5)
                                rc = 0;
                            if (rc != 0) {
                                if (rc == 5 && i != 0) {
                                    done = 1;
                                    rc = 0;
                                }
                            } else {
                            buf[i] = *h->buf->pos;
                            i++;
                            h->buf->pos++;
                            h->buf->left--;
                        }
                    } while (n > i && !done && rc == 0);
                    *out = i;
                }
            } else {
                rc = h->read(h, buf, n, out);
            }
            break;
        case 2:
        case 5:
        case 6:
            rc = h->read(h, buf, n, out);
            break;
        default:
            rc = 4;
            break;
        }
    }
    return rc;
}

int StarRec_IoReadUTF16(Io *h, unsigned short *buf, unsigned n, unsigned *out)
{
    int rc = 0;
    int c;
    int done = 0;
    unsigned i;
    if (h == 0)
        rc = 1;
    else if (buf == 0)
        rc = 2;
    else if (n == 0)
        rc = 2;
    else if (out == 0)
        rc = 2;
    else if (h->mode != 1)
        rc = 4;
    else {
        if (h->buf->w16 != 0)
            rc = io_fmt_default(h);
        if (rc == 0) {
            if (h->fmt == 0)
                rc = io_fmt_apply(h, 1);
            if (rc == 0) {
                if (h->csize != 1)
                    rc = 8;
                else {
                    i = 0;
                    do {
                        rc = io_get_char(h, &c);
                        if (rc != 0) {
                            if (rc == 5 && i != 0) {
                                done = 1;
                                rc = 0;
                            }
                        } else {
                            buf[i] = c;
                            i++;
                        }
                    } while (n > i && !done && rc == 0);
                    *out = i;
                    if (h->x.w60 == 0)
                        h->x.w60 = 3;
                }
            }
        }
    }
    return rc;
}

int StarRec_IoReadUTF32(Io *h, int *buf, unsigned n, unsigned *out)
{
    int rc = 0;
    int c;
    int done = 0;
    unsigned i;
    if (h == 0)
        rc = 1;
    else if (buf == 0)
        rc = 2;
    else if (n == 0)
        rc = 2;
    else if (out == 0)
        rc = 2;
    else if (h->mode != 1)
        rc = 4;
    else {
        if (h->buf->w16 != 0)
            rc = io_fmt_default(h);
        if (rc == 0) {
            if (h->fmt == 0)
                rc = io_fmt_apply(h, 1);
            if (rc == 0) {
                if (h->csize != 2)
                    rc = 8;
                else {
                    i = 0;
                    do {
                        rc = io_get_char(h, &c);
                        if (rc != 0) {
                            if (rc == 5 && i != 0) {
                                done = 1;
                                rc = 0;
                            }
                        } else {
                            buf[i] = c;
                            i++;
                        }
                    } while (n > i && !done && rc == 0);
                    *out = i;
                    if (h->x.w60 == 0)
                        h->x.w60 = 3;
                }
            }
        }
    }
    return rc;
}
