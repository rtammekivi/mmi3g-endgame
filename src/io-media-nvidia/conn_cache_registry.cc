/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int cr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) cr_gthr_##x()
#include <vector>

struct cr_lock {
    int d[2];
    cr_lock(void *m);
    ~cr_lock();
};
__asm__(".set _ZN7cr_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7cr_lockD1Ev, FUN_08165740");

struct INvConnectionCache {
    virtual void c0() = 0;
    virtual void c1() = 0;
    virtual void c2() = 0;
    virtual void Close() = 0;
    virtual void c4() = 0;
    virtual void c5() = 0;
    virtual void c6() = 0;
    virtual ~INvConnectionCache() {}
};

struct INvConnectionCacheFactory {
    struct CNvConnectionCache : virtual INvConnectionCache {
        CNvConnectionCache(unsigned short port, int timeout);
        ~CNvConnectionCache();
        void c0();
        void c1();
        void c2();
        void Close();
        void c4();
        void c5();
        void c6();
        char d[28];
    };
};
typedef INvConnectionCacheFactory::CNvConnectionCache cr_obj;
__asm__(".set _ZN25INvConnectionCacheFactory18CNvConnectionCacheC1Eti, FUN_08274060");

struct cr_ent {
    cr_obj *p;
    unsigned short key;
    int v;
};

typedef std::vector<cr_ent> cr_vec;
cr_vec::iterator cr_erase(cr_vec *, cr_vec::iterator) throw() __asm__("FUN_08275b20");
cr_vec::iterator cr_erase(cr_vec *, cr_vec::iterator, cr_vec::iterator) throw() __asm__("FUN_08275b80");

template<> void cr_vec::_M_insert_aux(cr_vec::iterator, const cr_ent &);
__asm__(".set _ZNSt6vectorI6cr_entSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_08275840");

extern cr_vec cr_list __asm__("d_08383448");
extern char cr_mutex[8] __asm__("d_08383454");

int cr_get(unsigned short key, int arg, INvConnectionCache **out) __asm__("FUN_08274f00");
int cr_get(const unsigned short key, int arg, INvConnectionCache **out)
{
    cr_lock g(cr_mutex);
    if (out == 0 || key == 0)
        return 0x8000000a;
    for (unsigned i = 0; i < cr_list.size(); i++) {
        if (cr_list[i].key == key) {
            *out = cr_list[i].p;
            return 0;
        }
    }
    cr_obj *c = new cr_obj(key, arg);
    if (c == 0) {
        *out = 0;
        return 0x8000000a;
    }
    *out = c;
    cr_ent e;
    e.p = c;
    e.key = key;
    e.v = arg;
    cr_list.push_back(e);
    return 0;
}

int cr_remove(unsigned short key) __asm__("FUN_082751a0");
int cr_remove(unsigned short key)
{
    cr_lock g(cr_mutex);
    for (unsigned i = 0; i < cr_list.size(); i++) {
        if (cr_list[i].key == key) {
            cr_list[i].p->Close();
            delete cr_list[i].p;
            cr_erase(&cr_list, cr_list.begin() + i);
            if (cr_list.size() == 0)
                cr_erase(&cr_list, cr_list.begin(), cr_list.end());
            return 0;
        }
    }
    return 0;
}
