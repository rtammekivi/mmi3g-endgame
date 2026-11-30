/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int ccc_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) ccc_gthr_##x()
#include <vector>

__asm__(".set _ZTV18INvConnectionCache, 0x082c14b8 - 8");
__asm__(".set _ZTVN25INvConnectionCacheFactory18CNvConnectionCacheE, 0x082c13ec - 8");
__asm__(".set _ZN7CNvLockC1Ev, FUN_08165320");

struct ccc_obj;

struct ccc_ent {
    ccc_obj *p;
    unsigned a;
    int flag;
    int b;
};
typedef std::vector<ccc_ent> ccc_vec;
template<> ccc_vec::iterator ccc_vec::erase(ccc_vec::iterator, ccc_vec::iterator);
__asm__(".set _ZNSt6vectorI7ccc_entSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_08275480");

struct CNvLock {
    CNvLock();
    char d[8];
};

struct INvConnectionCache {
    virtual void c0() = 0;
    virtual void c1() = 0;
    virtual void c2() = 0;
    virtual void c3() = 0;
    virtual void c4() = 0;
    virtual void c5() = 0;
    virtual void c6() = 0;
    virtual ~INvConnectionCache() {}
};

struct INvConnectionCacheFactory {
    struct CNvConnectionCache : virtual INvConnectionCache {
        ccc_vec v;
        CNvLock lock;
        unsigned short port;
        int timeout;
        CNvConnectionCache(unsigned short port, int timeout);
        ~CNvConnectionCache();
        void c0();
        void c1();
        void c2();
        void c3();
        void c4();
        void c5();
        void c6();
    };
};

INvConnectionCacheFactory::CNvConnectionCache::CNvConnectionCache(unsigned short p, int t)
    : port(p), timeout(t)
{
    v.clear();
}
