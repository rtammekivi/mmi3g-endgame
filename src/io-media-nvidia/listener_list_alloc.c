/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
struct e32 {
    int a[8];
};

struct it32 {
    struct e32 *cur;
};

struct lnode {
    struct lnode *next;
    struct lnode *prev;
    void *val;
};

struct lit {
    struct lnode *n;
};

struct llist {
    struct lnode *node;
};

void *node_alloc(unsigned n) __asm__("_ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj");
void node_free(void *p, unsigned n) __asm__("_ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj");

static inline int it32_ne(const struct it32 *x, const struct it32 *y)
{
    return x->cur != y->cur;
}

static inline void it32_inc(struct it32 *x)
{
    ++x->cur;
}

static inline const struct e32 *it32_deref(const struct it32 *x)
{
    return x->cur;
}

static inline void construct32(struct e32 *p, const struct e32 *v)
{
    if (p)
        *p = *v;
}

struct e32 *ucopy32(struct it32 first, struct it32 last, struct e32 *result) __asm__("FUN_080b5b00");
struct lnode *create_node(struct llist *l, void **v) __asm__("FUN_080b5b60");
struct lit list_erase(struct llist *l, struct lit *pos) __asm__("FUN_080b5ba0");

struct e32 *ucopy32(struct it32 first, struct it32 last, struct e32 *result)
{
    struct e32 *cur = result;

    for (; it32_ne(&first, &last); it32_inc(&first), ++cur)
        construct32(cur, it32_deref(&first));
    __asm__("" : : "m"(first));
    return cur;
}

struct lnode *create_node(struct llist *l, void **v)
{
    struct lnode *n = node_alloc(12);
    void **d = &n->val;

    if (d)
        *d = *v;
    return n;
}

struct lit list_erase(struct llist *l, struct lit *pos)
{
    struct lit r;
    struct lnode *n = pos->n;
    struct lnode *next = n->next;
    struct lnode *prev = n->prev;

    prev->next = next;
    next->prev = prev;
    node_free(n, 12);
    r.n = next;
    return r;
}
