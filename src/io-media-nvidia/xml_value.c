/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: strchr=0x08045d50 strlen=0x08045d20 strncmp=0x0804572c */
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
        struct mbuf data;
    } u;
};

char *strchr(const char *s, int c);
unsigned strlen(const char *s);
int strncmp(const char *a, const char *b, unsigned n);
int mbuf_set(struct mbuf *b, const char *s, int n) __asm__("FUN_0807efe0");
int xnode_add_text(struct xnode *p, const char *s, int n) __asm__("FUN_0807fb00");
void xnode_free(struct xnode *n) __asm__("FUN_0807f2c0");
struct xnode *xnode_path(struct xnode *p, const char *path, int create) __asm__("FUN_08080ce0");
char *xnode_text(struct xnode *e) __asm__("FUN_08080fe0");

char *xnode_path_text(struct xnode *n, const char *path) __asm__("FUN_08081020");
char *xnode_get_value(struct xnode *n, const char *path) __asm__("FUN_080810e0");
int xnode_set_value(struct xnode *n, const char *path, const char *text) __asm__("FUN_08081100");

char *xnode_path_text(struct xnode *n, const char *path)
{
    const char *e;
    int len;

again:
        e = strchr(path, '/');
        if (e)
            len = e - path;
        else {
            len = strlen(path);
            e = path + len;
        }
        n = n->child;
        if (n)
            do
                if ((n->type = 2) && n->u.el.name.len == len &&
                    strncmp(path, n->u.el.name.data, len) == 0)
                    break;
            while ((n = n->next));
        if (n == 0)
            return 0;
        if (*e) {
            path = e + 1;
            goto again;
        }
    return xnode_text(n);
}

char *xnode_get_value(struct xnode *n, const char *path)
{
    return xnode_path_text(n, path);
}

int xnode_set_value(struct xnode *n, const char *path, const char *text)
{
    struct xnode *e, *c;

    if (n->type != 2)
        return -1;
    e = xnode_path(n, path, text != 0);
    if (e == 0)
        return text ? -1 : 0;
    for (c = e->child; c; c = c->next)
        if (c->type == 4)
            break;
    if (text) {
        if (c) {
            if (*text)
                mbuf_set(&c->u.data, text, 0);
            else
                xnode_free(c);
        } else if (*text)
            xnode_add_text(e, text, 0);
    } else {
        if (c)
            xnode_free(c);
        if (e->child == 0)
            xnode_free(e);
    }
    return 0;
}
