/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: strcmp=0x08045a50 calloc=0x08045510 __get_errno_ptr=0x08045684 */
struct xdoc;

struct mwait {
    char p0[8];
    int x8;
    char pc[0x58 - 0xc];
    void *a;
    void *b;
    void *c;
    char p64[0x88 - 0x64];
};

extern const char str_mediafs[] __asm__("s_082a146c");
extern const char str_media_device[] __asm__("s_082a1508");
extern const char msg_found_device[] __asm__("s_082a1518");
extern const char str_null[] __asm__("s_082a153c");
extern const char str_playsforsure[] __asm__("s_082a1544");
extern const char str_shinwa[] __asm__("s_082a1554");

int strcmp(const char *a, const char *b);
void *calloc(unsigned n, unsigned size);
int *__get_errno_ptr(void);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
struct xdoc *xdoc_load(const char *path) __asm__("FUN_080802c0");
const char *xdoc_get(struct xdoc *x, const char *key) __asm__("FUN_080810e0");
void xdoc_free(struct xdoc *x) __asm__("FUN_0807f340");

int mdev_probe(const char *path, unsigned *flags) __asm__("FUN_0807db20");
struct mwait *mwait_create(void *a, void *b, void *c) __asm__("FUN_0807dbe0");

int mdev_probe(const char *path, unsigned *flags)
{
    struct xdoc *x = xdoc_load(path);
    const char *dev;

    if (x == 0)
        return -1;
    dev = xdoc_get(x, str_media_device);
    io_log(str_mediafs, 6, msg_found_device, dev ? dev : str_null, path);
    if (dev) {
        if (strcmp(str_playsforsure, dev) == 0)
            *flags |= 2;
        else if (strcmp(str_shinwa, dev) == 0)
            *flags |= 2;
    }
    xdoc_free(x);
    return 0;
}

struct mwait *mwait_create(void *a, void *b, void *c)
{
    struct mwait *w;

    if (a == 0 || b == 0 || c == 0) {
        *__get_errno_ptr() = 22;
        return 0;
    }
    w = calloc(1, sizeof(*w));
    if (w) {
        w->a = a;
        w->b = b;
        w->c = c;
        w->x8 = -1;
    } else
        *__get_errno_ptr() = 12;
    return w;
}
