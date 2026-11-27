/* asmtree-cflags: -gcc=2.95 -O1 */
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
        struct xnode *misc;
        struct mbuf name;
        struct mbuf data;
        struct {
            int x18;
            struct mbuf name;
        } el;
    } u;
    struct mbuf value;
};

struct xnode *xnode_new(int type) __asm__("FUN_0807f060");
void xnode_free(struct xnode *n) __asm__("FUN_0807f2c0");
int mbuf_append(struct mbuf *b, const char *s, int n) __asm__("FUN_0807ef60");
void xnode_append(struct xnode *p, struct xnode *c) __asm__("FUN_0807f960");
struct xnode *xnode_add_element(struct xnode *p, const char *name, int n) __asm__("FUN_0807f9a0");

int xnode_add_text(struct xnode *p, const char *s, int n) __asm__("FUN_0807fb00");
struct xnode *xnode_add_text_element(struct xnode *p, const char *name, const char *s, int n) __asm__("FUN_0807fbe0");

int xnode_add_text(struct xnode *p, const char *s, int n)
{
    struct xnode **tail = &p->child;
    struct xnode *last = 0;
    struct xnode *t;
    struct xnode *c;
    int r;

    for (t = p->child; t; t = last->next) {
        last = *tail;
        tail = &last->next;
    }
    if (last && last->type == 4)
        return mbuf_append(&last->u.data, s, n);
    c = xnode_new(4);
    if (c) {
        r = mbuf_append(&c->u.data, s, n);
        if (r != -1) {
            xnode_append(p, c);
            return 0;
        }
        xnode_free(c);
    }
    return -1;
}

struct xnode *xnode_add_text_element(struct xnode *p, const char *name, const char *s, int n)
{
    struct xnode *e = xnode_add_element(p, name, 0);

    if (e && s && xnode_add_text(e, s, n) == -1) {
        xnode_free(e);
        e = 0;
    }
    return e;
}
