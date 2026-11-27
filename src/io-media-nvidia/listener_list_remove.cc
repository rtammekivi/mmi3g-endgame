/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
struct lnode_base {
    lnode_base *next;
    lnode_base *prev;
};

struct lnode : lnode_base {
    void *val;
};

struct lit_base {
    lnode_base *n;
    lit_base(lnode_base *x) : n(x) {}
    lit_base() {}
    void incr() { n = n->next; }
    bool operator!=(const lit_base &o) const { return n != o.n; }
};

struct lit : lit_base {
    lit(lnode *x) : lit_base(x) {}
    lit() {}
    lit(const lit &o) : lit_base(o.n) {}
    void *&operator*() const { return static_cast<lnode *>(n)->val; }
    lit &operator++() { incr(); return *this; }
};

struct llist {
    lnode *node;
    lit begin() { return lit(static_cast<lnode *>(node->next)); }
    lit end() { return lit(node); }
    lit erase(lit pos) __asm__("FUN_080b5ba0");
    void remove(void *const &v) __asm__("FUN_080b5a80");
};

void llist::remove(void *const &v)
{
    lit first = begin();
    lit last = end();

    while (first != last) {
        lit next = first;

        ++next;
        if (*first == v)
            erase(first);
        first = next;
    }
}
