/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return */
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

struct lit list_insert(struct llist *l, struct lit *pos, void **v) __asm__("FUN_080b5a40");
struct lnode *create_node(struct llist *l, void **v) __asm__("FUN_080b5b60");

struct lit list_insert(struct llist *l, struct lit *pos, void **v)
{
    struct lit r;
    struct lnode *n = create_node(l, v);

    n->next = pos->n;
    n->prev = pos->n->prev;
    pos->n->prev->next = n;
    pos->n->prev = n;
    r.n = n;
    return r;
}
