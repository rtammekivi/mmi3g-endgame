/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: strcpy=0x08044fb8 _ZNSt4listI8fsq_itemSaIS0_EE6insertESt14_List_iteratorIS0_RS0_PS0_ERKS0_=0x081a2680 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <list>
#include <string.h>

struct fsq_item {
    char name[256];
    long x100;
    int x104;
};

typedef std::list<fsq_item> fsq_list;

template<> void std::_List_base<fsq_item, std::allocator<fsq_item> >::__clear();
__asm__(".set _ZNSt10_List_baseI8fsq_itemSaIS0_EE7__clearEv, FUN_081a22c0");

extern template class std::list<fsq_item>;

struct fsq_notify {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual int Notify(int id, int what);
};

struct fsq_scope {
    fsq_notify *n;
    int what;
    int id;
    fsq_scope(fsq_notify *nn, int i, int w, int start) : n(nn), what(w), id(i)
    {
        if (n && id != -1)
            { __typeof__(n) n__c = n; n__c->Notify(id, start); }
    }
    ~fsq_scope()
    {
        if (n && id != -1)
            { n->Notify(id, what); }
    }
};

struct fsq_unk {
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct fsq_cb;

struct fsq_ctl {
    int x0;
    fsq_cb *cb;
    int x8;
    int state;
};

struct fsq_obj {
    virtual void m0();
    char pad[60];
    fsq_ctl ctl;
    fsq_list items;
    char name[256];
    int x154;
    int x158;
    char pad15c[0x18c - 0x15c];
    char bufs[0x1e4 - 0x18c];
    unsigned esize;
    fsq_unk *x1e8;
    int notify_id;
    fsq_notify *notify;
    int open(const char *nm, int a, int b) __asm__("FUN_081a1440");
};

static inline bool NV_FAILED(int r) { return r < 0; }

int fsq_next(fsq_obj *o) __asm__("FUN_081a18c0");

static inline void fsq_release(fsq_unk *&p)
{
    fsq_unk *t = p;
    if (t) {
        p = 0;
        t->Release();
    }
}

int fsq_obj::open(const char * const nm, int a, int b)
{
    fsq_scope sc(notify, notify_id, 6, 3);
    if (__builtin_expect(x158 != 0, 0))
        { return 0x80000045; }
    fsq_item it;
    strcpy(it.name, nm);
    it.x100 = a;
    { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
    { __typeof__(it.x104) *pbv0_ = &(it.x104); *pbv0_ = b; }
    if (__builtin_expect(b == -1, 0))
        { x158 = 1; }
    items.push_back(it);
    switch (ctl.state) {
    case 1:
        { register int c__ __asm__("r6") = 5; ctl.state = c__; }
        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
        return fsq_next(this);
    case 2:
    case 3:
    case 4:
        return 0;
    case 5:
        return fsq_next(this);
    default:
        return 0x80000045;
    }
}
