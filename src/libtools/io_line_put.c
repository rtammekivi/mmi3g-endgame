typedef struct IoBuf { unsigned char *base, *pos; int size; unsigned left; int w16; } IoBuf;
typedef struct IoState { int p[15]; int w60; } IoState;
typedef struct Io { int w0[5]; int mode; int w24; IoBuf *buf; int w32[3]; int csize; int fmt; int w52[18]; IoState x; } Io;

extern int io_fmt_default(Io *h) __asm__("FUN_0001ab38");
extern int io_bom_write(Io *h) __asm__("FUN_0001aa90");
extern int io_write_header(Io *h) __asm__("FUN_0001ab94");
extern int io_put_char(Io *h, int c, int *full) __asm__("FUN_0001a6a0");
extern int io_flush(Io *h, int size, unsigned *n) __asm__("FUN_0001a3c8");

int StarRec_IoLinePut(Io *h, const char *s, unsigned *out)
{
    int rc = 0;
    int last = 0;
    unsigned total = 0;
    int full = 0;
    unsigned n = 0;
    unsigned i;
    char c;

    if (h == 0)
        rc = 1;
    else if (s == 0)
        rc = 2;
    else if (out == 0)
        rc = 2;
    else if (h->mode != 4)
        rc = 4;
    else if (h->csize != 0)
        rc = 8;
    else {
        rc = io_bom_write(h);
        if (rc == 0) {
            rc = io_write_header(h);
            if (rc == 0) {
                if (h->buf->w16 != 0)
                    rc = io_fmt_default(h);
                if (rc == 0) {
                    *out = 0;
                    i = 0;
                    do {
                        c = s[i];
                        if (c == 0) {
                            c = '\n';
                            last = 1;
                        } else {
                            (*out)++;
                        }
                        rc = io_put_char(h, c, &full);
                        if (rc == 0) {
                            if (full != 1) {
                                rc = io_flush(h, 1, &n);
                                total += n;
                                if (rc == 0) {
                                    rc = io_put_char(h, c, &full);
                                    if (rc == 0)
                                        i++;
                                } else {
                                    *out = total;
                                }
                            } else {
                                i++;
                            }
                        }
                    } while (!last && *out < 4096 && rc == 0);
                    if (rc == 0) {
                        if (h->buf->left != 0) {
                            rc = io_flush(h, 1, &n);
                            total += n;
                            if (rc != 0)
                                *out = total;
                        }
                    }
                }
            }
        }
    }
    return rc;
}

int StarRec_IoLinePutUTF16(Io *h, const unsigned short *s, unsigned *out)
{
    int rc = 0;
    int last = 0;
    unsigned total = 0;
    int full = 0;
    unsigned n = 0;
    unsigned i;
    unsigned short c;

    if (h == 0)
        rc = 1;
    else if (s == 0)
        rc = 2;
    else if (out == 0)
        rc = 2;
    else if (h->mode != 4)
        rc = 4;
    else if (h->csize != 1)
        rc = 8;
    else {
        rc = io_bom_write(h);
        if (rc == 0) {
            rc = io_write_header(h);
            if (rc == 0) {
                if (h->buf->w16 != 0)
                    rc = io_fmt_default(h);
                if (rc == 0) {
                    *out = 0;
                    i = 0;
                    do {
                        c = s[i];
                        if (c == 0) {
                            c = '\n';
                            last = 1;
                        } else {
                            (*out)++;
                        }
                        rc = io_put_char(h, c, &full);
                        if (rc == 0) {
                            if (full != 1) {
                                rc = io_flush(h, 2, &n);
                                total += n;
                                if (rc == 0) {
                                    rc = io_put_char(h, c, &full);
                                    if (rc == 0)
                                        i++;
                                } else {
                                    *out = total;
                                }
                            } else {
                                i++;
                            }
                        }
                    } while (!last && *out < 4096 && rc == 0);
                    if (rc == 0) {
                        if (h->buf->left != 0) {
                            rc = io_flush(h, 2, &n);
                            total += n;
                            if (rc != 0)
                                *out = total;
                        }
                    }
                }
            }
        }
    }
    return rc;
}

int StarRec_IoLinePutUTF32(Io *h, const int *s, unsigned *out)
{
    int rc = 0;
    int last = 0;
    unsigned total = 0;
    int full = 0;
    unsigned n = 0;
    unsigned i;
    int c;

    if (h == 0)
        rc = 1;
    else if (s == 0)
        rc = 2;
    else if (out == 0)
        rc = 2;
    else if (h->mode != 4)
        rc = 4;
    else if (h->csize != 2)
        rc = 8;
    else {
        rc = io_bom_write(h);
        if (rc == 0) {
            rc = io_write_header(h);
            if (rc == 0) {
                if (h->buf->w16 != 0)
                    rc = io_fmt_default(h);
                if (rc == 0) {
                    *out = 0;
                    i = 0;
                    do {
                        c = s[i];
                        if (c == 0) {
                            c = '\n';
                            last = 1;
                        } else {
                            (*out)++;
                        }
                        rc = io_put_char(h, c, &full);
                        if (rc == 0) {
                            if (full != 1) {
                                rc = io_flush(h, 4, &n);
                                total += n;
                                if (rc == 0) {
                                    rc = io_put_char(h, c, &full);
                                    if (rc == 0)
                                        i++;
                                } else {
                                    *out = total;
                                }
                            } else {
                                i++;
                            }
                        }
                    } while (!last && *out < 4096 && rc == 0);
                    if (rc == 0) {
                        if (h->buf->left != 0) {
                            rc = io_flush(h, 4, &n);
                            total += n;
                            if (rc != 0)
                                *out = total;
                        }
                    }
                }
            }
        }
    }
    return rc;
}
