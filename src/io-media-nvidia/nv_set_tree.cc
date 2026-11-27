/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 memcpy=0x0804524c */
struct item {
    short s[9];
};

struct lnode {
    lnode *next;
    lnode *prev;
    item val;
};

struct llist {
    lnode *node;
};

struct snode {
    int color;
    snode *parent;
    snode *left;
    snode *right;
    unsigned key;
};

struct sit {
    snode *n;
    sit() {}
    sit(snode *x) : n(x) {}
    sit(const sit &o) : n(o.n) {}
};

struct sset {
    snode *header;
    unsigned count;
};

extern "C" void *node_alloc(unsigned n) __asm__("_ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj");

sit set_lower_bound(sset *t, const unsigned *k) __asm__("FUN_08103d00");
sit set_do_insert(sset *t, snode *x, snode *y, const unsigned *v) __asm__("FUN_08103d40");
snode *set_create_node(sset *t, const unsigned *v) __asm__("FUN_08103e80");
void set_rebalance(snode *x, snode **root) __asm__("FUN_080a5a20");
lnode *list_create_node(llist *l, const item *v) __asm__("FUN_08103e40");

static inline bool kless(const unsigned &a, const unsigned &b)
{
    return a < b;
}

sit set_lower_bound(sset *t, const unsigned *k)
{
    snode *y = t->header;
    snode *x = t->header->parent;

    while (x != 0)
        if (!kless(x->key, *k))
            y = x, x = x->left;
        else
            x = x->right;
    return sit(y);
}

sit set_do_insert(sset *t, snode *x, snode *y, const unsigned *v)
{
    snode *z;

    if (y == t->header || x != 0 || kless(*v, y->key)) {
        z = set_create_node(t, v);
        y->left = z;
        if (y == t->header) {
            t->header->parent = z;
            t->header->right = z;
        } else if (y == t->header->left)
            t->header->left = z;
    } else {
        z = set_create_node(t, v);
        y->right = z;
        if (y == t->header->right)
            t->header->right = z;
    }
    z->parent = y;
    z->left = 0;
    z->right = 0;
    set_rebalance(z, &t->header->parent);
    ++t->count;
    return sit(z);
}

lnode *list_create_node(llist *l, const item *v)
{
    lnode *p = (lnode *)node_alloc(sizeof(lnode));

    {
        item *q = &p->val;

        if (q != 0)
            __builtin_memcpy(q, v, sizeof(item));
    }
    return p;
}
