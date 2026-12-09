typedef struct Io {
    char w0[188];
    char *data;
    unsigned int cap;
    unsigned int len;
    unsigned int pos;
} Io;

extern void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n);

int io_mem_read(Io *h, void *p, unsigned int n, unsigned int *out) __asm__("FUN_0001d194");
int io_mem_write(Io *h, void *p, unsigned int n, unsigned int *out) __asm__("FUN_0001d220");

int io_mem_read(Io *h, void *p, unsigned int n, unsigned int *out)
{
    int rc = 0;
    unsigned int pos, len;
    if (h == 0)
        rc = 1;
    else if (p == 0)
        rc = 2;
    else if (n == 0)
        rc = 2;
    else if (out == 0)
        rc = 2;
    else {
        pos = h->pos;
        len = h->len;
        if (pos >= len) {
            *out = rc;
            rc = 5;
        } else {
            if (pos + n > len)
                *out = len - pos;
            else
                *out = n;
            StarRec_PAL_memcpy(p, h->data + h->pos, *out);
            h->pos += *out;
        }
    }
    return rc;
}

int io_mem_write(Io *h, void *p, unsigned int n, unsigned int *out)
{
    int rc = 0;
    unsigned int pos, cap;
    if (h == 0)
        rc = 1;
    else if (p == 0)
        rc = 2;
    else if (n == 0)
        rc = 2;
    else if (out == 0)
        rc = 2;
    else {
        pos = h->pos;
        cap = h->cap;
        if (pos >= cap)
            rc = 5;
        else {
            if (pos + n > cap)
                *out = cap - pos;
            else
                *out = n;
            StarRec_PAL_memcpy(h->data + h->pos, p, *out);
            h->pos += *out;
            if (h->pos > h->len)
                h->len = h->pos;
        }
    }
    return rc;
}
