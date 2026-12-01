/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 __cxa_rethrow=0x0804500c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int cd_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) cd_gthr_##x()
#include <vector>

__asm__(".set _ZTV18INvConnectionCache, 0x082c14b8 - 8");
__asm__(".set _ZTVN25INvConnectionCacheFactory18CNvConnectionCacheE, 0x082c13ec - 44");
__asm__(".set _ZN7CNvLockD1Ev, FUN_08165400");
__asm__(".global FUN_08273f20\n.set FUN_08273f20, _ZN25INvConnectionCacheFactory18CNvConnectionCacheC2Eti");
__asm__(".global FUN_08274060\n.set FUN_08274060, _ZN25INvConnectionCacheFactory18CNvConnectionCacheC1Eti");
__asm__(".global FUN_082741a0\n.set FUN_082741a0, _ZN25INvConnectionCacheFactory18CNvConnectionCacheD2Ev");
__asm__(".global FUN_08274380\n.set FUN_08274380, _ZN25INvConnectionCacheFactory18CNvConnectionCacheD1Ev");
__asm__(".global FUN_08274540\n.set FUN_08274540, _ZN25INvConnectionCacheFactory18CNvConnectionCacheD0Ev");

struct cd_v0 {
};
struct cd_ref {
    virtual int AddRef();
    virtual int Release();
};

struct cd_obj : virtual cd_v0, virtual cd_ref {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual int Close();
};

struct cd_ent {
    cd_obj *p;
    unsigned a;
    int flag;
    int b;
};
typedef std::vector<cd_ent> cd_vec;
cd_vec::iterator cd_erase(cd_vec *, cd_vec::iterator, cd_vec::iterator) throw() __asm__("FUN_08275480");

__asm__(".set _ZN7CNvLockC1Ev, FUN_08165320");

struct CNvLock {
    CNvLock();
    ~CNvLock();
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
        cd_vec v;
        CNvLock lock;
        unsigned short port;
        int timeout;
        CNvConnectionCache(unsigned short port, int timeout);
        void c0();
        void c1();
        void c2();
        void c3();
        void c4();
        void c5();
        void c6();
        ~CNvConnectionCache();
    };
};

INvConnectionCacheFactory::CNvConnectionCache::CNvConnectionCache(const unsigned short p, const int t)
{
    port = p;
    timeout = t;
    cd_erase(&v, v.begin(), v.end());
}

INvConnectionCacheFactory::CNvConnectionCache::~CNvConnectionCache()
{
    for (unsigned i = 0; i < v.size(); i++) {
        v[i].p->Close();
        v[i].p->Release();
    }
    cd_erase(&v, v.begin(), v.end());
}
