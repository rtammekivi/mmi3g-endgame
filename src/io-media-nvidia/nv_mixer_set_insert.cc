/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return */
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

sret set_insert(sset *t, const unsigned *v) __asm__("FUN_080a5580");
void sit_decr(sit *it) __asm__("FUN_080a5880");
sit set_do_insert(sset *t, snode *x, snode *y, const unsigned *v) __asm__("FUN_080a5920");

static inline bool kless(const unsigned &a, const unsigned &b)
{
    return a < b;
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
