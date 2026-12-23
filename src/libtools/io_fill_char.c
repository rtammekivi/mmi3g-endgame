typedef struct IoBuf { char *base, *pos; int size; unsigned left; int w16; } IoBuf;
typedef struct Io { int w0[6]; int nl; IoBuf *buf; int w32[2]; int endian; enum IoCharSize { IO_CHAR_8, IO_CHAR_16, IO_CHAR_32 } csize; } Io;
extern int io_take_char(Io *h, unsigned *c) __asm__("FUN_0001a21c");
extern int io_read(Io *h, char *p, int n, unsigned *got) __asm__("FUN_0001a2f4");
extern void *StarRec_PAL_memcpy(void *d, const void *s, unsigned n);

static inline int io_decode(Io *h, const char *p, unsigned *c)
{
    int rc = 0;

    switch (h->csize) {
    default:
        rc = 10;
        break;
    case 0:
        *c = (unsigned char)*p;
        break;
    case 2:
        if (h->endian == 1)
            *c = (p[0] << 24) | ((unsigned char)p[1] << 16) | ((unsigned char)p[2] << 8) | (unsigned char)p[3];
        else
            *c = (p[3] << 24) | ((unsigned char)p[2] << 16) | ((unsigned char)p[1] << 8) | (unsigned char)p[0];
        break;
    case 1:
        if (h->endian == 1)
            *c = ((unsigned char)p[0] << 8) | (unsigned char)p[1];
        else
            *c = ((unsigned char)p[1] << 8) | (unsigned char)p[0];
        break;
    }
    return rc;
}

int FUN_0001a440(Io *h, unsigned *c, unsigned n)
{
    int rc = 0;
    unsigned got = 0;
    char tmp[4] = {0};
    unsigned have = 0;

    if (h == 0)
        rc = 1;
    else if (c == 0)
        rc = 2;
    else if (h->buf->left >= n)
        rc = io_take_char(h, c);
    else {
        if (h->buf->left != 0) {
            have = h->buf->left;
            StarRec_PAL_memcpy(tmp, h->buf->pos, have);
        }
        rc = io_read(h, h->buf->base, h->buf->size, &got);
        if (rc == 0 || rc == 5) {
            if (have == 0) {
                if (h->buf->left >= n)
                    rc = io_take_char(h, c);
            } else {
                if (h->buf->left >= n - have) {
                    StarRec_PAL_memcpy(tmp + have, h->buf->pos, n - have);
                    h->buf->left -= n - have;
                    h->buf->pos += have;
                    rc = io_decode(h, tmp, c);
                }
            }
        }
    }
    return rc;
}
