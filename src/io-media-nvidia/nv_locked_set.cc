/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nls_lock {
    int d[2];
    nls_lock(void *m) throw();
    ~nls_lock() throw();
};
__asm__(".set _ZN8nls_lockC1EPv, FUN_08165640");
__asm__(".set _ZN8nls_lockD1Ev, FUN_08165740");

struct nls_obj {
    int a;
    int b;
    int v;
};

int nv_locked_set(nls_obj *o, int v) __asm__("FUN_082736c0");
int nv_locked_set(nls_obj *o, int v)
{
    nls_lock l(o);
    if (__builtin_expect(v == 0, 0))
        return 0x8000000e;
    o->v = v;
    return 0;
}
