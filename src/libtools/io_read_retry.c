typedef struct B { int w0, w4, size, w12, w16, w20; } B;
typedef struct Io {
    int (*write)(struct Io *h, char *p, unsigned n, unsigned *out);
    void *f4, *f8;
    int (*tell)(struct Io *h, int *pos);
    int w16, w20, w24;
    B *buf;
} Io;

extern void StarRec_PAL_msleep(int ms);

int FUN_0001a2f4(Io *h, char *p, unsigned n, unsigned *outn)
{
    int rc = 0;
    int pos = 0;
    unsigned done = 0;
    if (h == 0)
        rc = 1;
    else if (outn == 0 || p == 0)
        rc = 2;
    else {
        rc = h->tell(h, &pos);
        if (rc != 0) {
            h->buf->w20 = done;
            if (rc == 7)
                rc = 0;
        } else
            h->buf->w20 = pos;
        while (rc == 0 && done < n) {
            rc = h->write(h, p + done, n - done, outn);
            done += *outn;
            StarRec_PAL_msleep(0);
        }
        if (rc == 0 || rc == 5) {
            h->buf->w12 += done;
            h->buf->w4 = h->buf->w0;
        } else {
            h->buf->w12 = 0;
            h->buf->w20 = 0;
        }
    }
    if (outn != 0)
        *outn = done;
    return rc;
}
