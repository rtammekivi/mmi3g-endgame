extern int uio_hasExtensions(int h);
extern int read_i4(int h, int *p);
extern int read_ni4(int h, int *buf, int n);
extern int write_i4(int h, int *p);
extern int write_ni4(int h, int *buf, int n);

int ident_read_b(int h, int *buf, int n)
{
    int r = read_ni4(h, buf, n * 2);

    if (r < 0)
        return r;
    if (r != n * 2)
        return -1;
    return n;
}

int ident_getExtensionType(int h, int *out)
{
    int r;
    int v;

    if (uio_hasExtensions(h) == 0)
        return 0;
    r = read_i4(h, &v);
    if (r != 1)
        return r;
    *out = v & 0xffffff;
    return (int)(v & 0xff000000) >> 24;
}

int ident_putExtensionType(int h, int type, int val)
{
    int v;

    if (uio_hasExtensions(h) == 0)
        return -1;
    v = (type << 24) | (val & 0xffffff);
    return write_i4(h, &v);
}

int ident_write(int h, int *buf, int n)
{
    int r = ident_putExtensionType(h, 2, n * 2);

    if (r < 0)
        return r;
    r = write_ni4(h, buf, n * 2);
    if (r < 0)
        return r;
    if (r != n * 2)
        return -1;
    return n;
}
