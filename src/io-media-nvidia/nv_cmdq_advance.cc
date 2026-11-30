/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -linkonce=_ZNSt10_List_baseI8fsq_itemSaIS0_EE7__clearEv=FUN_081a22c0,_ZN8hc_QueueI7fsq_cmdEC1Ej=FUN_081a2300,_ZN8hc_QueueI7fsq_cmdED1Ev=FUN_081a2460 -lsda=FUN_081a2300=d_0837d3ac,FUN_081a2460=d_0837d3b6 */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc _ZdaPv=0x08045984 */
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

struct hc_Mutex {
    int d[2];
    hc_Mutex();
    ~hc_Mutex();
};
__asm__(".set _ZN8hc_MutexC1Ev, FUN_08165320");
__asm__(".set _ZN8hc_MutexD1Ev, FUN_08165400");

struct hc_Sem {
    int d[2];
    hc_Sem(unsigned init, unsigned max);
    ~hc_Sem();
};
__asm__(".set _ZN6hc_SemC1Ejj, FUN_08165c00");
__asm__(".set _ZN6hc_SemD1Ev, FUN_08165d00");

struct hc_QListener;

template <class T> struct hc_Queue {
    T *buf;
    hc_Mutex mutex;
    hc_Sem free_sem;
    hc_Sem used_sem;
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    hc_QListener *listener;
    hc_Queue(unsigned n);
    ~hc_Queue();
};

template <class T> hc_Queue<T>::hc_Queue(unsigned n)
    : free_sem(n, n), used_sem(0, n)
{
    size = n;
    count = 0;
    rd = 0;
    wr = 0;
    listener = 0;
    buf = new T[n];
}

template <class T> hc_Queue<T>::~hc_Queue()
{
    if (buf)
        delete[] buf;
}

struct fsq_cmd {
    char d[0x114];
};

template <class T> void _ca_clr(std::list<T> *l) { l->clear(); }
template <class T> void _ca_new(void *p, unsigned n) { new (p) hc_Queue<T>(n); }
template <class T> void _ca_del(hc_Queue<T> *q) { q->~hc_Queue(); }
template void _ca_clr<fsq_item>(std::list<fsq_item> *l);
template void _ca_new<fsq_cmd>(void *p, unsigned n);
template void _ca_del<fsq_cmd>(hc_Queue<fsq_cmd> *q);
