/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return -linkonce= -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc atexit=0x08045b1c _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 */
#include <map>

__asm__(".set _ZNSt8_Rb_treeIjjSt9_IdentityIjESt4lessIjESaIjEE8_M_eraseEPSt13_Rb_tree_nodeIjE, FUN_080a54a0\n"
        ".set _ZNKSt8_Rb_treeIjjSt9_IdentityIjESt4lessIjESaIjEE4findERKj, FUN_080a5500\n"
        ".set _ZNSt8_Rb_treeIjjSt9_IdentityIjESt4lessIjESaIjEE13insert_uniqueERKj, FUN_080a5580");

template <class K> struct nv_set {
    typedef std::_Rb_tree<K, K, std::_Identity<K>, std::less<K>, std::allocator<K> > rep;
    typedef typename rep::const_iterator iterator;
    rep t;
    iterator find(const K &x) const { return t.find(x); }
    iterator end() const { return t.end(); }
    std::pair<iterator, bool> insert(const K &x)
    {
        std::pair<typename rep::iterator, bool> p = t.insert_unique(x);
        return std::pair<iterator, bool>(p.first, p.second);
    }
};

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");
extern "C" void *_Znaj(unsigned int n);
void nv_mix_tcf(void) __asm__("FUN_080a53a0");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
extern const char s_dup[] __asm__("s_082a6014");
extern const char s_out_range[] __asm__("s_082a604c");
extern const char s_in_range[] __asm__("s_082a6074");

struct nv_place {
};
inline void *operator new(unsigned int, void *p, nv_place) { return p; }

struct NvTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf(new char[0x2000]) {}
};

static inline nv_trace *nv_trace_get()
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        std::atexit(nv_mix_tcf);
    }
    return &nv_trace_obj;
}

struct nv_closer {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int lock(int h, int mode);
};

struct nv_guard {
    nv_closer *owner;
    int mode;
    int h;
    nv_guard(nv_closer *o, int hh, int id) : owner(o), mode(9), h(hh)
    {
        if (owner && h != -1)
            owner->lock(h, id);
    }
    ~nv_guard()
    {
        if (owner && h != -1)
            owner->lock(h, mode);
    }
};

struct nv_route {
    unsigned out;
    int on;
    unsigned in;
};

struct DspMixer {
    int set_routes(nv_route *r, unsigned n) __asm__("FUN_08145540");
};

struct nv_mix_ch {
    int a;
    int b;
    int c;
    int d;
    int e;
};

struct nv_obj {
    void *vptr;
    int x4;
    DspMixer *x8;
    int x12;
    nv_mix_ch ch[5];
    nv_closer *owner;
    int h;
    int set_routes(nv_route *list, unsigned n) __asm__("FUN_080a4d20");
};

int nv_obj::set_routes(nv_route *list, unsigned n)
{
    nv_guard g(owner, h, 8);
    unsigned i;
    if (__builtin_expect(!x8, 0))
        return 0x8000000a;
    if (__builtin_expect(!list, 0))
        return 0x8000000e;
    if (__builtin_expect(n > 5, 0))
        return 0x8000000f;
    if (n == 0)
        return 1;
    nv_set<unsigned> s;
    for (i = 0; i < n; i++) {
        nv_route *e = (nv_route *)(i * sizeof(nv_route) + (unsigned)list);
        if (e->out - 1 > 4) {
            nv_trace_print(nv_trace_get(), 1, s_out_range, i + 1, e->out);
            return 0x8000000f;
        }
        if (s.find(e->out) != s.end()) {
            nv_trace_print(nv_trace_get(), 1, s_dup, ++i, e->out);
            return 0x8000000f;
        }
        s.insert(e->out);
    }
    for (unsigned j = 0; j < n; j++) {
        nv_route *e = (nv_route *)(j * sizeof(nv_route) + (unsigned)list);
        if (e->on) {
            if (e->in > 7) {
            nv_trace_print(nv_trace_get(), 1, s_in_range, ++j, e->in);
                return 0x8000000f;
            }
        } else
            e->in = 0;
    }
    int r = x8->set_routes(list, n);
    return r;
}
