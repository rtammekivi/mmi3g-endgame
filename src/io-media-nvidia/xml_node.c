/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: malloc=0x08045300 memset=0x08045954 free=0x08045e64 */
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
            struct mbuf name;
            char *attrs;
            int nattrs;
        } elem;
        struct {
            int x18;
            struct mbuf text;
        } text;
        struct {
            struct mbuf name;
            struct mbuf value;
        } pi;
        struct mbuf data;
    } u;
};

void *malloc(unsigned n);
void *memset(void *p, int c, unsigned n);
void free(void *p);
void mbuf_clear(struct mbuf *b) __asm__("FUN_0807ee20");

struct xnode *xnode_new(int type) __asm__("FUN_0807f060");
void xnode_unlink(struct xnode *n) __asm__("FUN_0807f180");
void xnode_clear(struct xnode *n) __asm__("FUN_0807f1c0");
void xnode_free(struct xnode *n) __asm__("FUN_0807f2c0");
struct xnode *xdoc_new(void) __asm__("FUN_0807f300");
int xdoc_free(struct xnode *d) __asm__("FUN_0807f340");
void xml_set_error_handler(void (*fn)(const char *msg)) __asm__("FUN_0807f380");

#define xml_error_handler (*(void (**)(const char *))0x08380988)

struct xnode *xnode_new(int type)
{
    unsigned size;
    struct xnode *n;

    switch (type) {
    case 0:
        size = 24;
        break;
    case 1:
        size = 44;
        break;
    case 2:
        size = 40;
        break;
    case 3:
        size = 48;
        break;
    case 4:
        size = 36;
        break;
    default:
        return 0;
    }
    n = malloc(size);
    if (n) {
        memset(n, 0, size);
        n->prev = &n->next;
        n->type = type;
    }
    return n;
}

void xnode_unlink(struct xnode *n)
{
    if ((*n->prev = n->next) != 0)
        n->next->prev = n->prev;
    n->prev = &n->next;
    n->parent = 0;
}

void xnode_clear(struct xnode *n)
{
    struct xnode *e;

    xnode_unlink(n);
    while (n->child)
        xnode_clear(n->child);
    e = n;
    switch (e->type) {
    case 0:
        break;
    case 1:
        mbuf_clear(&e->u.elem.name);
        if (e->u.elem.attrs) {
            free(e->u.elem.attrs);
            e->u.elem.attrs = 0;
            e->u.elem.nattrs = 0;
        }
        break;
    case 2:
        mbuf_clear(&e->u.text.text);
        break;
    case 3:
        mbuf_clear(&e->u.pi.name);
        mbuf_clear(&e->u.pi.value);
        break;
    case 4:
        mbuf_clear(&e->u.data);
        break;
    }
}

void xnode_free(struct xnode *n)
{
    xnode_clear(n);
    free(n);
}

struct xnode *xdoc_new(void)
{
    struct xnode *d = xnode_new(1);

    if (d) {
        d->root = d;
        return d;
    }
    return 0;
}

int xdoc_free(struct xnode *d)
{
    if (d->type == 1) {
        xnode_free(d->root);
        return 0;
    }
    return -1;
}

void xml_set_error_handler(void (*fn)(const char *msg))
{
    xml_error_handler = fn;
}
