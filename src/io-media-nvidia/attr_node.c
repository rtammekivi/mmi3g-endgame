/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: strlen=0x08045d20 strcpy=0x08044fb8 free=0x08045e64 strcmp=0x08045a50 memcpy=0x0804524c */
struct attr {
    char *name;
    char *value;
};

struct node {
    struct attr *attrs;
    struct node **children;
    unsigned short nattr;
    unsigned short nchildren;
    char busy;
    char name[1];
};

extern const char str_empty[] __asm__("s_082a03a0");

unsigned strlen(const char *s);
char *strcpy(char *d, const char *s);
void free(void *p);
int strcmp(const char *a, const char *b);
void *memcpy(void *d, const void *s, unsigned n);
void *xmalloc(unsigned n) __asm__("FUN_0807bb00");
void *xrealloc(void *p, unsigned n) __asm__("FUN_0807bb40");

struct node *node_new(const char *name) __asm__("FUN_08077d80");
void node_free(struct node *n) __asm__("FUN_08077e00");
int node_delete(struct node *n) __asm__("FUN_08077ea0");
struct attr *node_find_attr(struct node *n, const char *name) __asm__("FUN_08077ee0");
char *node_name(struct node *n) __asm__("FUN_08077f40");
int node_set_attr(struct node *n, const char *name, const char *value) __asm__("FUN_08077f60");
int node_insert(struct node *n, struct node *c, int pos) __asm__("FUN_08078120");
char *node_get_attr(struct node *n, const char *name) __asm__("FUN_080781c0");
struct attr *node_attr_at(struct node *n, unsigned i) __asm__("FUN_08078200");
struct node *node_child_at(struct node *n, unsigned i) __asm__("FUN_08078240");
struct node *node_remove(struct node *n, unsigned i) __asm__("FUN_08078280");
struct node *node_find(struct node *n, const char *name, const char *attr, const char *value) __asm__("FUN_08078300");
struct node *node_add(struct node *n, const char *name, const char *attr, const char *value) __asm__("FUN_080783a0");

struct node *node_new(const char *name)
{
    struct node *n;

    if (!name)
        name = str_empty;
    n = xmalloc(strlen(name) + 14);
    if (n) {
        n->attrs = 0;
        n->children = 0;
        n->nattr = n->nchildren = n->busy = 0;
        strcpy(n->name, name);
    }
    return n;
}

void node_free(struct node *n)
{
    unsigned i;
    struct attr *a;
    struct node **c;

    if ((i = n->nattr) != 0) {
        a = n->attrs + i;
        do {
            a--;
            free(a->name);
        } while (--i);
        free(a);
    }
    if ((i = n->nchildren) != 0) {
        c = n->children + i;
        do {
            c--;
            node_free(*c);
        } while (--i);
        free(c);
    }
    free(n);
}

int node_delete(struct node *n)
{
    if (n->busy)
        return -1;
    node_free(n);
    return 0;
}

struct attr *node_find_attr(struct node *n, const char *name)
{
    unsigned i;
    struct attr *a;

    if ((i = n->nattr) != 0) {
        a = n->attrs;
        do {
            if (strcmp(name, a->name) == 0)
                return a;
            a++;
        } while (--i);
    }
    return 0;
}

char *node_name(struct node *n)
{
    return n->name;
}

int node_set_attr(struct node *n, const char *name, const char *value)
{
    struct attr *a;
    unsigned nlen;
    char *buf;
    unsigned cnt;
    int i;

    a = node_find_attr(n, name);
    if (value) {
        nlen = strlen(name) + 1;
        buf = xmalloc(nlen + strlen(value) + 1);
        if (!buf)
            return -1;
        if (a)
            free(a->name);
        else {
            cnt = n->nattr;
            a = xrealloc(n->attrs, (cnt + 1) * sizeof(struct attr));
            if (!a) {
                free(buf);
                return -1;
            }
            n->attrs = a;
            n->nattr = cnt + 1;
            a += cnt;
        }
        a->name = memcpy(buf, name, nlen);
        a->value = strcpy(buf + nlen, value);
    } else if (a) {
        i = a - n->attrs;
        free(a->name);
        if (--n->nattr == 0) {
            free(n->attrs);
            n->attrs = 0;
        } else
            for (; i != n->nattr; a++, i++)
                a[0] = a[1];
    }
    return 0;
}

int node_insert(struct node *n, struct node *c, int pos)
{
    unsigned cnt;
    struct node **p;

    cnt = n->nchildren;
    p = n->children;
    if (c->busy || (p = xrealloc(p, (cnt + 1) * sizeof(*p))) == 0)
        return -1;
    n->nchildren = cnt + 1;
    n->children = p;
    p += cnt;
    if (pos < 0 || (unsigned)pos >= cnt)
        pos = cnt;
    else
        do {
            p--;
            p[1] = p[0];
        } while (--cnt != pos);
    c->busy = 1;
    *p = c;
    return pos;
}

char *node_get_attr(struct node *n, const char *name)
{
    struct attr *a = node_find_attr(n, name);

    return a ? a->value : 0;
}

struct attr *node_attr_at(struct node *n, unsigned i)
{
    return i < n->nattr ? &n->attrs[i] : 0;
}

struct node *node_child_at(struct node *n, unsigned i)
{
    return i < n->nchildren ? n->children[i] : 0;
}

struct node *node_remove(struct node *n, unsigned i)
{
    unsigned cnt;
    struct node **p;
    struct node *c;

    cnt = n->nchildren;
    if (i >= cnt)
        c = 0;
    else {
        p = n->children;
        c = p[i];
        c->busy = 0;
        for (; i != cnt; i++)
            p[0] = p[1];
        if ((n->nchildren = cnt - 1) == 0) {
            free(n->children);
            n->children = 0;
        }
    }
    return c;
}

struct node *node_find(struct node *n, const char *name, const char *attr, const char *value)
{
    unsigned i;
    struct node **p;
    struct node *c;
    struct attr *a;

    if ((i = n->nchildren) != 0) {
        p = n->children;
        do {
            c = *p++;
            if (name && strcmp(name, c->name) != 0)
                continue;
            if (attr) {
                a = node_find_attr(c, attr);
                if (value) {
                    if (!a || strcmp(value, a->value) != 0)
                        continue;
                } else if (a)
                    continue;
            }
            return c;
        } while (--i);
    }
    return 0;
}

struct node *node_add(struct node *n, const char *name, const char *attr, const char *value)
{
    struct node *c;

    if ((c = node_find(n, name, attr, value)) != 0)
        return c;
    if ((c = node_new(name)) != 0) {
        if ((!attr || node_set_attr(c, attr, value) >= 0) && node_insert(n, c, -1) >= 0)
            return c;
        node_delete(c);
    }
    return 0;
}
