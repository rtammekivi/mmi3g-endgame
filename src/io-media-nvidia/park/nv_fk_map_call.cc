/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct fk_lock {
    int d[2];
    fk_lock(void *m);
    ~fk_lock();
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

int fk_obj_c(fk_obj *o) __asm__("FUN_0817b180");
int fk_obj_d(fk_obj *o, int a, int b, int c, int d, int e) __asm__("FUN_0817b1a0");
int fk_mgr_c(fk_mgr *m, fk_obj *o) __asm__("FUN_0817ac40");
int fk_mgr_d(fk_mgr *m, fk_obj *o, int a, int b, int c, int d, int e) __asm__("FUN_0817ada0");
int fk_mgr_c(fk_mgr *m, fk_obj *o)
{
    fk_lock l(m->mutex);
    fk_obj *k = o;
    if (__builtin_expect(m->map.find(k) == m->map.end(), 0))
        return 0x80000016;
    return fk_obj_c(k);
}
int fk_mgr_d(fk_mgr *m, fk_obj *o, int a, int b, int c, int d, int e)
{
    fk_lock l(m->mutex);
    fk_obj *k = o;
    if (__builtin_expect(m->map.find(k) == m->map.end(), 0))
        return 0x80000016;
    return fk_obj_d(k, a, b, c, d, e);
}
__asm__(".set _ZN7fk_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7fk_lockD1Ev, FUN_08165740");
