/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fk_lock {
    int d[2];
    fk_lock(void *m) throw();
    ~fk_lock() throw();
};

struct fk_obj;

struct fk_node;

struct fk_iter {
    fk_node *n;
    fk_iter(fk_node *p) : n(p) {}
    fk_iter(const fk_iter &o) : n(o.n) {}
    bool operator==(const fk_iter &o) const { return n == o.n; }
};

struct fk_tree {
    fk_node *header;
    int count;
    int cmp;
    fk_iter find(fk_obj *const &k) throw() __asm__("FUN_0817bc80");
    fk_iter end() { return header; }
};

struct fk_mgr {
    void *vptr;
    fk_tree map;
    char mutex[8];
};

int fk_obj_a(fk_obj *o, int a) throw() __asm__("FUN_0817b140");
int fk_obj_b(fk_obj *o) throw() __asm__("FUN_0817b160");

int fk_mgr_a(fk_mgr *m, fk_obj *o, int a) __asm__("FUN_0817ab00");
int fk_mgr_b(fk_mgr *m, fk_obj *o) __asm__("FUN_0817aba0");

int fk_mgr_a(fk_mgr *m, fk_obj *o, int a)
{
    fk_lock l(m->mutex);
    fk_obj *k = o;
    if (__builtin_expect(m->map.find(k) == m->map.end(), 0))
        return 0x80000016;
    return fk_obj_a(k, a);
}

int fk_mgr_b(fk_mgr *m, fk_obj *o)
{
    fk_lock l(m->mutex);
    fk_obj *k = o;
    if (__builtin_expect(m->map.find(k) == m->map.end(), 0))
        return 0x80000016;
    return fk_obj_b(k);
}

__asm__(".set _ZN7fk_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7fk_lockD1Ev, FUN_08165740");
