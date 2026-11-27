/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 */
struct mval {
    unsigned key;
    unsigned val;
};

struct mnode {
    int color;
    mnode *parent;
    mnode *left;
    mnode *right;
    mval v;
};

struct mit {
    mnode *n;
    mit() {}
    mit(mnode *x) : n(x) {}
    mit(const mit &o) : n(o.n) {}
    void dec() __asm__("FUN_080a5880");
    mit &operator--() { dec(); return *this; }
    bool operator==(const mit &o) const { return n == o.n; }
};

struct mres {
    mit first;
    bool second;
    mres(const mit &a, const bool &b) : first(a), second(b) {}
};

struct mmap {
    mnode *header;
    unsigned count;
    mit begin() { return mit(header->left); }
    mres insert_unique(const mval &v) __asm__("FUN_0810e420");
    mit do_insert(mnode *x, mnode *y, const mval &v) __asm__("FUN_0810e4e0");
    mnode *create_node(const mval &v) __asm__("FUN_0810e5e0");
};

extern "C" void *node_alloc(unsigned n) __asm__("_ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj");
void map_rebalance(mnode *x, mnode **root) __asm__("FUN_080a5a20");

static inline bool kless(const unsigned &a, const unsigned &b)
{
    return a < b;
}

mres mmap:: insert_unique(const mval &v)
{
    mnode *y = header;
    mnode *x = header->parent;
    bool comp = true;

    while (x != 0) {
        y = x;
        comp = kless(v.key, x->v.key);
        x = comp ? x->left : x->right;
    }
    mit j(y);
    if (comp) {
        if (j == begin())
            return mres(do_insert(x, y, v), true);
        else
            --j;
    }
    if (kless(j.n->v.key, v.key))
        return mres(do_insert(x, y, v), true);
    return mres(j, false);
}

mit mmap:: do_insert(mnode *x, mnode *y, const mval &v)
{
    mnode *z;

    if (y == header || x != 0 || kless(v.key, y->v.key)) {
        z = create_node(v);
        y->left = z;
        if (y == header) {
            header->parent = z;
            header->right = z;
        } else if (y == header->left)
            header->left = z;
    } else {
        z = create_node(v);
        y->right = z;
        if (y == header->right)
            header->right = z;
    }
    z->parent = y;
    z->left = 0;
    z->right = 0;
    map_rebalance(z, &header->parent);
    ++count;
    return mit(z);
}

mnode *mmap:: create_node(const mval &v)
{
    mnode *p = (mnode *)node_alloc(sizeof(mnode));

    {
        mval *q = &p->v;

        if (q != 0)
            *q = v;
    }
    return p;
}
