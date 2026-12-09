typedef struct Io {
    char w0[188];
    char *data;
    unsigned int cap;
    unsigned int len;
    unsigned int pos;
} Io;

int io_mem_getbase(Io *h, int *out) __asm__("FUN_0001d308");
int io_mem_getptr(Io *h, char **out) __asm__("FUN_0001d334");

int io_mem_getbase(Io *h, int *out)
{
    int rc = 0;
    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else
        *out = h->pos;
    return rc;
}

int io_mem_getptr(Io *h, char **out)
{
    int rc = 0;
    if (h == 0)
        rc = 1;
    else if (out == 0)
        rc = 2;
    else
        *out = h->data + h->pos;
    return rc;
}
