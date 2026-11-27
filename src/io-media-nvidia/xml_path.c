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
    struct xnode *attrs;
    struct mbuf name;
};

char *strchr(const char *s, int c);
unsigned strlen(const char *s);
int strncmp(const char *a, const char *b, unsigned n);
struct xnode *xnode_add_element(struct xnode *p, const char *name, int n) __asm__("FUN_0807f9a0");

struct xnode *xnode_path(struct xnode *p, const char *path, int create) __asm__("FUN_08080ce0");

struct xnode *xnode_path(struct xnode *p, const char *path, int create)
{
    const char *end;
    int len;
    struct xnode *c;
    struct xnode *n;

again:
        end = strchr(path, '/');
        if (end)
            len = end - path;
        else {
            len = strlen(path);
            end = path + len;
        }
        if ((c = p->child) != 0)
            do
                if ((c->type = 2) && c->name.len == len && strncmp(path, c->name.data, len) == 0)
                    break;
            while ((c = c->next) != 0);
        if (c == 0) {
            if (!create || (n = xnode_add_element(p, path, len)) == 0)
                return 0;
            c = n;
        }
        n = c;
        if (*end == 0)
            return n;
        p = n;
        path = end + 1;
        goto again;
}
