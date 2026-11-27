/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: fwrite=0x08045c0c fopen=0x08045930 fclose=0x08045990 */
struct mbuf {
    char *data;
    int len;
    int max;
};

struct xnode {
    char p0[0x18];
    struct mbuf path;
};

struct xsink {
    char *p;
    int left;
};

extern const char str_mode_wt[] __asm__("s_082a18c4");

unsigned fwrite(const void *p, unsigned size, unsigned n, void *f);
void *fopen(const char *path, const char *mode);
int fclose(void *f);
int xdoc_write(struct xnode *d, int (*write)(void *arg, const char *s, int n), void *arg) __asm__("FUN_08080ae0");
int xsink_write(void *arg, const char *data, int n) __asm__("FUN_08080b60");

int xdoc_write_string(struct xnode *d, char *buf, int size) __asm__("FUN_08080bc0");
int file_write(void *f, const char *s, int n) __asm__("FUN_08080c00");
int xdoc_write_file(struct xnode *d, void *f) __asm__("FUN_08080c20");
int xdoc_save(struct xnode *d, const char *path) __asm__("FUN_08080c60");

int xdoc_write_string(struct xnode *d, char *buf, int size)
{
    struct xsink s;

    s.p = buf;
    s.left = size;
    if (size) {
        s.left = size - 1;
        *buf = 0;
    }
    return xdoc_write(d, xsink_write, &s);
}

int file_write(void *f, const char *s, int n)
{
    return fwrite(s, 1, n, f);
}

int xdoc_write_file(struct xnode *d, void *f)
{
    return xdoc_write(d, file_write, f);
}

int xdoc_save(struct xnode *d, const char *path)
{
    void *f;
    int r;

    if (path == 0 && *path == 0) {
        path = d->path.data;
        if (path == 0 || *path == 0)
            return -1;
    }
    f = fopen(path, str_mode_wt);
    if (f == 0)
        return -1;
    r = xdoc_write_file(d, f);
    fclose(f);
    return r;
}
