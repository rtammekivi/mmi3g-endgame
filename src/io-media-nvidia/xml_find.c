/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: strcmp=0x08045a50 malloc=0x08045300 realloc=0x080457d4 */
struct mbuf {
    char *data;
    int len;
    int max;
};

struct xnode {
    int type;
    struct xnode *root;
    struct xnode *parent;
    struct xnode **prev;
    struct xnode *next;
    struct xnode *child;
    union {
        struct {
            struct xnode *attrs;
            struct mbuf name;
        } el;
        struct {
            struct mbuf path;
            struct xnode **list;
            int cap;
        } doc;
        struct mbuf data;
    } u;
};

int strcmp(const char *a, const char *b);
void *malloc(unsigned n);
void *realloc(void *p, unsigned n);
struct xnode *xnode_path(struct xnode *p, const char *path, int create) __asm__("FUN_08080ce0");
struct xnode *xnode_path_find(struct xnode *p, const char *path) __asm__("FUN_08080e20");

int xnode_find_all(struct xnode *p, const char *path, struct xnode **out, int max) __asm__("FUN_08080e40");
int xnode_find(struct xnode *p, const char *path, struct xnode **out, int max) __asm__("FUN_08080ee0");
struct xnode **xdoc_find_list(struct xnode *d, const char *path, const char *sub) __asm__("FUN_08080f00");
char *xnode_text(struct xnode *e) __asm__("FUN_08080fe0");

int xnode_find_all(struct xnode *p, const char *path, struct xnode **out, int max)
{
    int n = 0;
    struct xnode *e = xnode_path(p, path, 0);
    struct xnode *c;

    if (e) {
        if (n < max)
            out[n] = e;
        n++;
        if (e->type == 2)
            for (c = e->next; c; c = c->next)
                if (c->type == 2 && e->u.el.name.len == c->u.el.name.len &&
                    strcmp(e->u.el.name.data, c->u.el.name.data) == 0) {
                    if (n < max)
                        out[n] = c;
                    n++;
                }
    }
    return n;
}

int xnode_find(struct xnode *p, const char *path, struct xnode **out, int max)
{
    return xnode_find_all(p, path, out, max);
}

struct xnode **xdoc_find_list(struct xnode *d, const char *path, const char *sub)
{
    struct xnode *e;
    struct xnode **p;
    int n;

    if (d->u.doc.list == 0) {
        d->u.doc.cap = 10;
        if ((d->u.doc.list = malloc(10 * sizeof(*p))) == 0)
            return 0;
        d->u.doc.list[0] = 0;
    }
    e = xnode_path_find(d, path);
    if (e) {
        for (;;) {
            n = xnode_find_all(e, sub, d->u.doc.list, d->u.doc.cap);
            if (n == -1)
                return 0;
            if (n + 1 < d->u.doc.cap)
                goto done;
            n += 5;
            p = realloc(d->u.doc.list, n * sizeof(*p));
            if (p) {
                d->u.doc.list = p;
                d->u.doc.cap = n;
            }
        }
    done:
        d->u.doc.list[n] = 0;
    }
    return d->u.doc.list;
}

char *xnode_text(struct xnode *e)
{
    struct xnode *c;

    if (e->type == 2)
        for (c = e->child; c; c = c->next)
            if (c->type == 4)
                return c->u.data.data;
    return 0;
}
