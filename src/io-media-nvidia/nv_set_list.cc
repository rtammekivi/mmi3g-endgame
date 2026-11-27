/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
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

struct lit {
    lnode *n;
    lit(lnode *x) : n(x) {}
    lit(const lit &o) : n(o.n) {}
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
    bool operator==(const sit &o) const { return n == o.n; }
};

struct sret {
    sit it;
    bool ok;
    sret(const sit &a, const bool &b) : it(a), ok(b) {}
};

struct sset {
    snode *header;
    unsigned count;
};

extern "C" void node_free(void *p, unsigned n) __asm__("_ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj");

void list_clear(llist *l) __asm__("FUN_081037a0");
sit set_insert_hint(sset *t, sit pos, const unsigned *v) __asm__("FUN_081037e0");
lit list_insert(llist *l, lit pos, const item *v) __asm__("FUN_08103900");
sret set_insert(sset *t, const unsigned *v) __asm__("FUN_08103940");
void sit_incr(sit *it) __asm__("FUN_08103a00");
void sit_decr(sit *it) __asm__("FUN_080a5880");
sit set_do_insert(sset *t, snode *x, snode *y, const unsigned *v) __asm__("FUN_08103d40");
lnode *list_create_node(llist *l, const item *v) __asm__("FUN_08103e40");

static inline bool kless(const unsigned &a, const unsigned &b)
{
    return a < b;
}

void list_clear(llist *l)
{
    lnode *cur = l->node->next;

    while (cur != l->node) {
        lnode *tmp = cur;
        cur = cur->next;
        node_free(tmp, sizeof(lnode));
    }
    lnode *h = l->node;
    h->next = h;
    h->prev = h;
}

sit set_insert_hint(sset *t, sit pos, const unsigned *v)
{
    if (pos.n == t->header->left) {
        if (t->count > 0 && kless(*v, pos.n->key))
            return set_do_insert(t, pos.n, pos.n, v);
        return set_insert(t, v).it;
    } else if (pos.n == t->header) {
        if (kless(t->header->right->key, *v))
            return set_do_insert(t, 0, t->header->right, v);
        return set_insert(t, v).it;
    } else {
        sit before = pos;

        sit_decr(&before);
        if (kless(before.n->key, *v) && kless(*v, pos.n->key)) {
            if (before.n->right == 0)
                return set_do_insert(t, 0, before.n, v);
            return set_do_insert(t, pos.n, pos.n, v);
        }
        return set_insert(t, v).it;
    }
}

lit list_insert(llist *l, lit pos, const item *v)
{
    lnode *tmp = list_create_node(l, v);

    tmp->next = pos.n;
    tmp->prev = pos.n->prev;
    pos.n->prev->next = tmp;
    pos.n->prev = tmp;
    return lit(tmp);
}

sret set_insert(sset *t, const unsigned *v)
{
    snode *y = t->header;
    snode *x = t->header->parent;
    bool comp = true;

    while (x != 0) {
        y = x;
        comp = kless(*v, x->key);
        x = comp ? x->left : x->right;
    }
    sit j(y);
    if (comp) {
        if (j == sit(t->header->left))
            return sret(set_do_insert(t, x, y, v), true);
        sit_decr(&j);
    }
    if (kless(j.n->key, *v))
        return sret(set_do_insert(t, x, y, v), true);
    return sret(j, false);
}

void sit_incr(sit *it)
{
    if (it->n->right != 0) {
        it->n = it->n->right;
        while (it->n->left != 0)
            it->n = it->n->left;
    } else {
        snode *y = it->n->parent;

        while (it->n == y->right) {
            it->n = y;
            y = y->parent;
        }
        if (it->n->right != y)
            it->n = y;
    }
}
