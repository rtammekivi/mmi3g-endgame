/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: memset=0x08045954 _setjmp=0x08045cd8 memcpy=0x0804524c */
struct xnode {
    int type;
};

struct xwriter {
    int (*write)(void *arg, const char *s, int n);
    void *arg;
    int indent;
    int total;
    char env[0x5c - 0x10];
};

struct xsink {
    char *p;
    int left;
};

void *memset(void *p, int c, unsigned n);
int _setjmp(void *env);
void *memcpy(void *d, const void *s, unsigned n);
void xml_write_node(struct xwriter *w, struct xnode *n) __asm__("FUN_08080a00");

int xdoc_write(struct xnode *d, int (*write)(void *arg, const char *s, int n), void *arg) __asm__("FUN_08080ae0");
int xsink_write(void *arg, const char *data, int n) __asm__("FUN_08080b60");

int xdoc_write(struct xnode *d, int (*write)(void *arg, const char *s, int n), void *arg)
{
    struct xwriter w;
    int r;

    if (d->type != 1)
        return -1;
    memset(&w, 0, sizeof(w));
    w.write = write;
    w.arg = arg;
    if ((r = _setjmp(w.env)) == 0) {
        xml_write_node(&w, d);
        r = w.total;
    }
    return r;
}

int xsink_write(void *arg, const char *data, int n)
{
    struct xsink *s = arg;
    int left = s->left;
    int k;

    if (left) {
        k = left;
        if (k > n)
            k = n;
        memcpy(s->p, data, k);
        s->p += k;
        *s->p = 0;
        s->left -= k;
    }
    return n;
}
