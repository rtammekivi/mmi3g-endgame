/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
struct ev32 {
    unsigned long long key;
    int d[6];
};

struct ev36 {
    long long key;
    int rev;
    int d[6];
};

struct it36 {
    struct ev36 *p;
};

struct lnode {
    struct lnode *next;
    struct lnode *prev;
    int v;
};

void node_free(void *p, unsigned n) __asm__("_ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj");
void adjust_heap32(struct ev32 *first, int hole, int len, struct ev32 v, int c) __asm__("FUN_080b4e60");
void adjust_heap36(struct it36 first, int hole, int len, struct ev36 v, int c) __asm__("FUN_080b4c60");

void make_heap32(struct ev32 *first, struct ev32 *last, int c) __asm__("FUN_080b49c0");
void make_heap36(struct it36 first, struct it36 last, int c) __asm__("FUN_080b4a60");
void list_clear(struct lnode **l) __asm__("FUN_080b4b20");
void push_heap36(struct it36 first, int hole, int top, struct ev36 v, int c) __asm__("FUN_080b4b60");

#define less36(x, y) ({ const struct ev36 *a_ = (x), *b_ = (y); a_->rev ? a_->key < b_->key : a_->key > b_->key; })

void make_heap32(struct ev32 *first, struct ev32 *last, int c)
{
    int len = last - first;
    int parent;

    if (len < 2)
        return;
    parent = (len - 2) / 2;
    for (;;) {
        struct ev32 v = first[parent];

        adjust_heap32(first, parent, len, v, 0);
        if (parent == 0)
            return;
        parent--;
    }
}

void make_heap36(struct it36 first, struct it36 last, int c)
{
    int len = last.p - first.p;
    int parent;

    if (len < 2)
        return;
    parent = (len - 2) / 2;
    for (;;) {
        struct ev36 v = first.p[parent];

        adjust_heap36(first, parent, len, v, 0);
        if (parent == 0)
            return;
        parent--;
    }
}

void list_clear(struct lnode **l)
{
    struct lnode *h = *l;
    struct lnode *n = h->next;

    while (n != h) {
        struct lnode *t = n;

        n = n->next;
        node_free(t, 12);
        h = *l;
    }
    h->next = h;
    h->prev = h;
}

void push_heap36(struct it36 first, int hole, int top, struct ev36 v, int c)
{
    int parent = (hole - 1) / 2;

    while (hole > top && less36(&first.p[parent], &v)) {
        first.p[hole] = first.p[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    first.p[hole] = v;
}
