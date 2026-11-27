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
};

int xml_is_name(const char *s, int n) __asm__("FUN_0807f480");
struct xnode *xnode_add_element(struct xnode *p, const char *name, int n) __asm__("FUN_0807f9a0");

struct xnode *xml_tag(struct xnode *p, struct mbuf *tok) __asm__("FUN_0807fc40");

struct xnode *xml_tag(struct xnode *p, struct mbuf *tok)
{
    int n;
    struct xnode *e;

    if (tok->data[1] == '/')
        return p ? p->parent : 0;
    for (n = 1; xml_is_name(tok->data + 1, n); n++)
        ;
    n--;
    e = xnode_add_element(p, tok->data + 1, n);
    if (tok->data[tok->len - 2] == '/')
        return p;
    return e;
}
