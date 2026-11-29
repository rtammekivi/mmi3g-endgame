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
        struct {
            struct mbuf name;
            struct mbuf value;
        } pi;
    } u;
    struct mbuf value;
};

int xml_is_name(const char *s, int n) __asm__("FUN_0807f480");
struct xnode *xnode_new(int type) __asm__("FUN_0807f060");
void xnode_free(struct xnode *n) __asm__("FUN_0807f2c0");
int mbuf_append(struct mbuf *b, const char *s, int n) __asm__("FUN_0807ef60");

void xnode_append(struct xnode *p, struct xnode *c) __asm__("FUN_0807f960");
struct xnode *xnode_add_element(struct xnode *p, const char *name, int n) __asm__("FUN_0807f9a0");
int xnode_add_pi(struct xnode *p, const char *name, const char *value) __asm__("FUN_0807fa40");
int xnode_add_text(struct xnode *p, const char *s, int n) __asm__("FUN_0807fb00");
struct xnode *xnode_add_text_element(struct xnode *p, const char *name, const char *s, int n) __asm__("FUN_0807fbe0");

int xnode_add_pi(struct xnode *p, const char *name, const char *value)
{
    struct xnode *n;
    struct xnode **tail;
    struct xnode *t;
    int r;

    if (name && !xml_is_name(name, 0))
        return -1;
    if (name && !value)
        return -1;
    n = xnode_new(3);
    if (n) {
        if (name) {
            r = mbuf_append(&n->u.pi.name, name, 0);
            if (r == -1)
                goto fail;
            if (value) {
                r = mbuf_append(&n->u.pi.value, value, 0);
                if (r == -1) {
fail:
                    xnode_free(n);
                    return -1;
                }
            }
        }
        n->root = p->root;
        tail = &p->u.misc;
        for (t = p->u.misc; t; t = t->next)
            tail = &t->next;
        n->prev = tail;
        *tail = n;
    }
    return 0;
}
