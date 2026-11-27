/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: fgetc=0x08045ad4 fopen=0x08045930 fclose=0x08045990 */
struct mbuf {
    char *data;
    int len;
    int max;
};

struct xnode {
    char p0[0x18];
    struct mbuf path;
};

extern const char str_mode_r[] __asm__("s_082a17ec");

int fgetc(void *f);
void *fopen(const char *path, const char *mode);
int fclose(void *f);
int mbuf_set(struct mbuf *b, const char *s, int n) __asm__("FUN_0807efe0");
struct xnode *xdoc_new(void) __asm__("FUN_0807f300");
int xdoc_free(struct xnode *d) __asm__("FUN_0807f340");
int xml_parse(struct xnode *d, int (*get)(void *), void *arg) __asm__("FUN_0807fe00");

int str_getc(const char **pp) __asm__("FUN_080800e0");
int xml_parse_string(struct xnode *d, const char *s) __asm__("FUN_08080120");
int file_getc(void *f) __asm__("FUN_08080160");
int xml_parse_file(struct xnode *d, void *f) __asm__("FUN_08080180");
int xml_load_path(struct xnode *d, const char *path) __asm__("FUN_080801c0");
struct xnode *xdoc_load(const char *path) __asm__("FUN_08080260");

int str_getc(const char **pp)
{
    const char *s = *pp;

    if (*s == 0)
        return -1;
    *pp = s + 1;
    return (unsigned char)*s;
}

int xml_parse_string(struct xnode *d, const char *s)
{
    return xml_parse(d, (int (*)(void *))str_getc, &s);
}

int file_getc(void *f)
{
    return fgetc(f);
}

int xml_parse_file(struct xnode *d, void *f)
{
    return xml_parse(d, file_getc, f);
}

int xml_load_path(struct xnode *d, const char *path)
{
    void *f = fopen(path, str_mode_r);
    int r;

    if (f == 0)
        return -1;
    mbuf_set(&d->path, path, 0);
    r = xml_parse_file(d, f);
    fclose(f);
    return r;
}

struct xnode *xdoc_load(const char *path)
{
    struct xnode *d;

    if (path && (d = xdoc_new()) != 0) {
        if (xml_load_path(d, path) != -1)
            return d;
        xdoc_free(d);
    }
    return 0;
}
