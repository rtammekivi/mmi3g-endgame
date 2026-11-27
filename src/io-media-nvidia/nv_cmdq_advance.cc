/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <list>

struct fsq_item {
    char name[256];
    unsigned x100;
    unsigned x104;
};

typedef std::list<fsq_item> fsq_list;

template<> fsq_list::iterator fsq_list::erase(iterator pos);
__asm__(".set _ZNSt4listI8fsq_itemSaIS0_EE5eraseESt14_List_iteratorIS0_RS0_PS0_E, FUN_081a26c0");

struct fsq_obj {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual int wake();
    char pad[76];
    fsq_list items;
    char name[256];
    unsigned x154;
};

int fsq_next(fsq_obj *o) __asm__("FUN_081a18c0");
int fsq_run_play(fsq_obj *o) __asm__("FUN_081a1980");
int fsq_vf_500(char *p) __asm__("FUN_081a0500");
int fsq_vf_700(char *p) __asm__("FUN_081a0700");

int fsq_advance(fsq_obj *o) __asm__("FUN_081a21c0");
int fsq_advance(fsq_obj *o)
{
    if (!o->items.empty()) {
        if (++o->x154 > o->items.front().x104)
            o->items.erase(o->items.begin());
        else
            return fsq_run_play(o);
    }
    return fsq_next(o);
}

int fsq_vf_wake(fsq_obj *o) __asm__("FUN_081a2240");
int fsq_vf_wake(fsq_obj *o)
{
    return o->wake();
}

int fsq_thunk_500(char *p) __asm__("FUN_081a2260");
int fsq_thunk_500(char *p)
{
    return fsq_vf_500(p - 64);
}

int fsq_thunk_700(char *p) __asm__("FUN_081a2280");
int fsq_thunk_700(char *p)
{
    return fsq_vf_700(p - 64);
}

int fsq_thunk_wake(char *p) __asm__("FUN_081a22a0");
int fsq_thunk_wake(char *p)
{
    return fsq_vf_wake((fsq_obj *)(p - 64));
}

template void std::_List_base<fsq_item, std::allocator<fsq_item> >::__clear();
__asm__(".global FUN_081a22c0\n.set FUN_081a22c0, _ZNSt10_List_baseI8fsq_itemSaIS0_EE7__clearEv");
