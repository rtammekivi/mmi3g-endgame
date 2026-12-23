typedef struct IoBuf { unsigned char *base, *pos; int size; unsigned left; int w16; } IoBuf;
typedef struct IoState { int p[15]; int w60; } IoState;
typedef struct Io { int w0[5]; int mode; int w24; IoBuf *buf; int w32[3]; int csize; int fmt; int w52[18]; IoState x; } Io;

extern int io_fmt_default(Io *h) __asm__("FUN_0001ab38");
extern int io_fmt_apply(Io *h, int v) __asm__("FUN_0001a8d4");
extern int io_get_char(Io *h, int *c) __asm__("FUN_0001a5b0");
extern int io_read(Io *h, unsigned char *p, int n, unsigned *got) __asm__("FUN_0001a2f4");

int StarRec_IoLineGet(Io *h, char *s, unsigned n)
{
    int rc = 0;
    unsigned i = 0;
    int done = 0;
    unsigned got = 0;
    char c;

    if (h == 0)
        rc = 1;
    else if (s == 0)
        rc = 2;
    else if (n <= 1)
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
                if (h->csize == 0) {
                    do {
                        if (h->buf->left == 0)
                            rc = io_read(h, h->buf->base, h->buf->size, &got);
                        if (h->buf->left != 0 && rc == 5)
                            rc = 0;
                        if (rc != 0) {
                            if (rc == 5 && i != 0) {
                                done = 1;
                                rc = 0;
                                s[i] = 0;
                            } else if (i == 0) {
                                *s = 0;
                            }
                        } else {
                            c = *h->buf->pos;
                            if ((unsigned char)c > '\r') {
                                s[i] = c;
                                i++;
                                h->buf->pos++;
                                h->buf->left--;
                            } else if ((unsigned char)c == '\n') {
                                s[i] = 0;
                                done = 1;
                                h->buf->pos++;
                                h->buf->left--;
                            } else if ((unsigned char)c == '\r') {
                                s[i] = 0;
                                done = 1;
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
                                s[i] = c;
                                i++;
                                h->buf->pos++;
                                h->buf->left--;
                            }
                        }
                    } while (i < n - 1 && !done && rc == 0);
                    if (rc == 0) {
                        if (!done) {
                            if (h->buf->left == 0) {
                                rc = io_read(h, h->buf->base, h->buf->size, &got);
                                if (rc == 5 && h->buf->left != 0)
                                    rc = 0;
                            }
                            if (rc != 0) {
                                if (rc == 5)
                                    rc = 0;
                            } else {
                                if (*h->buf->pos == '\r') {
                                    s[i] = 0;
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
                                } else if (*h->buf->pos == '\n') {
                                    s[i] = 0;
                                    h->buf->pos++;
                                    h->buf->left--;
                                } else {
                                    rc = 6;
                                    s[i] = 0;
                                }
                            }
                        }
                    }
                    if (h->x.w60 == 0)
                        h->x.w60 = 3;
                } else {
                    rc = 8;
                }
            }
        }
    }
    return rc;
}

int StarRec_IoLineGetUTF16(Io *h, unsigned short *s, unsigned n)
{
    int rc = 0;
    unsigned i = 0;
    int done = 0;
    int c = 0;

    if (h == 0)
        rc = 1;
    else if (s == 0)
        rc = 2;
    else if (n == 0)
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
                    do {
                        rc = io_get_char(h, &c);
                        if (rc != 0) {
                            if (rc == 5 && i != 0) {
                                done = 1;
                                rc = 0;
                                *s = 0;
                            }
                        } else if (c == '\n') {
                            done = 1;
                            *s = 0;
                        } else {
                            *s++ = c;
                            i++;
                        }
                    } while (i < n - 1 && !done && rc == 0);
                    if (rc == 0) {
                        if (!done) {
                            rc = io_get_char(h, &c);
                            if (rc != 0) {
                                if (rc == 5)
                                    rc = 0;
                            } else if (c != '\n') {
                                rc = 6;
                                h->buf->pos -= 2;
                                h->buf->left += 2;
                            }
                        }
                    }
                    if (h->x.w60 == 0)
                        h->x.w60 = 3;
                }
            }
        }
    }
    return rc;
}

int StarRec_IoLineGetUTF32(Io *h, int *s, unsigned n)
{
    int rc = 0;
    unsigned i = 0;
    int done = 0;
    int c = 0;

    if (h == 0)
        rc = 1;
    else if (s == 0)
        rc = 2;
    else if (n == 0)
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
                    do {
                        rc = io_get_char(h, &c);
                        if (rc != 0) {
                            if (rc == 5 && i != 0) {
                                done = 1;
                                rc = 0;
                                *s = 0;
                            }
                        } else if (c == '\n') {
                            done = 1;
                            *s = 0;
                        } else {
                            *s++ = c;
                            i++;
                        }
                    } while (i < n - 1 && !done && rc == 0);
                    if (rc == 0) {
                        if (!done) {
                            rc = io_get_char(h, &c);
                            if (rc != 0) {
                                if (rc == 5)
                                    rc = 0;
                            } else if (c != '\n') {
                                rc = 6;
                                h->buf->pos -= 4;
                                h->buf->left += 4;
                            }
                        }
                    }
                    if (h->x.w60 == 0)
                        h->x.w60 = 3;
                }
            }
        }
    }
    return rc;
}
