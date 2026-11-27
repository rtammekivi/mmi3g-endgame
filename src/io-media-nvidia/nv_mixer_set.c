/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 */
struct map_node {
    int color;
    struct map_node *parent;
    struct map_node *left;
    struct map_node *right;
    unsigned key;
};

struct map_it {
    struct map_node *n[1];
    char z[0];
};

struct map_ret {
    struct map_node *n;
};

struct map {
    struct map_node *header;
    unsigned count;
};

void *node_alloc(unsigned n) __asm__("_ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj");

void map_it_dec(struct map_it *it) __asm__("FUN_080a5880");
struct map_ret map_insert(struct map *t, struct map_node *x, struct map_node *y, const unsigned *v) __asm__("FUN_080a5920");
void map_rebalance(struct map_node *x, struct map_node **root) __asm__("FUN_080a5a20");
struct map_node *map_create_node(struct map *t, const unsigned *v) __asm__("FUN_080a5b40");
void rb_rotate_left(struct map_node *x, struct map_node **root) __asm__("FUN_080a5b80");
void rb_rotate_right(struct map_node *x, struct map_node **root) __asm__("FUN_080a5c00");
void t_081426c0(void) __asm__("FUN_080a5c80");
int ret0_080a5ca0(void);
void f_081426c0(void) __asm__("FUN_081426c0");

static inline _Bool key_less(unsigned a, unsigned b)
{
    return a < b;
}

void map_it_dec(struct map_it *it)
{
    struct map_node *n = it->n[0];

    if (n->color == 0 && n->parent->parent == n)
        it->n[0] = n->right;
    else if (n->left != 0) {
        struct map_node *y = n->left;

        while (y->right != 0)
            y = y->right;
        it->n[0] = y;
    } else {
        struct map_node *y = n->parent;

        while (it->n[0] == y->left) {
            it->n[0] = y;
            y = y->parent;
        }
        it->n[0] = y;
    }
}

struct map_ret map_insert(struct map *t, struct map_node *x, struct map_node *y, const unsigned *v)
{
    struct map_node *z;
    struct map_ret r;

    if (y == t->header || x != 0 || key_less(*v, y->key)) {
        z = map_create_node(t, v);
        y->left = z;
        if (y == t->header) {
            t->header->parent = z;
            t->header->right = z;
        } else if (y == t->header->left)
            t->header->left = z;
    } else {
        z = map_create_node(t, v);
        y->right = z;
        if (y == t->header->right)
            t->header->right = z;
    }
    z->parent = y;
    z->left = 0;
    z->right = 0;
    map_rebalance(z, &t->header->parent);
    ++t->count;
    r.n = z;
    return r;
}

void map_rebalance(struct map_node *x, struct map_node **root)
{
    x->color = 0;
    while (x != *root && x->parent->color == 0) {
        if (x->parent == x->parent->parent->left) {
            struct map_node *y = x->parent->parent->right;

            if (y && y->color == 0) {
                x->parent->color = 1;
                y->color = 1;
                x->parent->parent->color = 0;
                x = x->parent->parent;
            } else {
                if (x == x->parent->right) {
                    x = x->parent;
                    rb_rotate_left(x, root);
                }
                x->parent->color = 1;
                x->parent->parent->color = 0;
                rb_rotate_right(x->parent->parent, root);
            }
        } else {
            struct map_node *y = x->parent->parent->left;

            if (y && y->color == 0) {
                x->parent->color = 1;
                y->color = 1;
                x->parent->parent->color = 0;
                x = x->parent->parent;
            } else {
                if (x == x->parent->left) {
                    x = x->parent;
                    rb_rotate_right(x, root);
                }
                x->parent->color = 1;
                x->parent->parent->color = 0;
                rb_rotate_left(x->parent->parent, root);
            }
        }
    }
    (*root)->color = 1;
}

struct map_node *map_create_node(struct map *t, const unsigned *v)
{
    struct map_node *p = node_alloc(sizeof(struct map_node));

    {
        unsigned *q = &p->key;

        if (q != 0)
            *q = *v;
    }
    return p;
}

void rb_rotate_left(struct map_node *x, struct map_node **root)
{
    struct map_node *y = x->right;

    x->right = y->left;
    if (y->left != 0)
        y->left->parent = x;
    y->parent = x->parent;

    if (x == *root)
        *root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;
    y->left = x;
    x->parent = y;
}

void rb_rotate_right(struct map_node *x, struct map_node **root)
{
    struct map_node *y = x->left;

    x->left = y->right;
    if (y->right != 0)
        y->right->parent = x;
    y->parent = x->parent;

    if (x == *root)
        *root = y;
    else if (x == x->parent->right)
        x->parent->right = y;
    else
        x->parent->left = y;
    y->right = x;
    x->parent = y;
}

void t_081426c0(void)
{
    f_081426c0();
}

int ret0_080a5ca0(void)
{
    return 0;
}
