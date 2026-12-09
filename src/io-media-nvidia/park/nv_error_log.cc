/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 fprintf=0x0804557c strlen=0x08045d20 strcpy=0x08044fb8 strcat=0x080455a0 sprintf=0x08045aec time=0x080459d8 localtime=0x08045948 asctime=0x08044fc4 __cxa_call_unexpected=0x08045228 */
#include <pthread.h>
#pragma weak pthread_create
static inline int nel_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) nel_gthr_##x()
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <string>

typedef std::basic_string<unsigned short> ustr;
template<> void ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> ustr::size_type ustr::_S_empty_rep_storage[4];

extern const char s_errors_log[] __asm__("s_082c1500");
extern const char s_not_m_pt[] __asm__("s_082c150c");
extern const char s_nvptr_h[] __asm__("s_082c1514");
extern const char s_assert[] __asm__("s_082c152c");
extern const char s_dash[] __asm__("s_082c154c");
extern const char s_fmt[] __asm__("s_082c1550");
extern const char s_m_pt[] __asm__("s_082c1568");

#define NV_STDERR ((FILE *)0x08380678)

template <class T> struct NvPtr {
    T *m_pT;
    NvPtr() : m_pT(0) {}
    ~NvPtr()
    {
        if (T *p = m_pT) {
            m_pT = 0;
            p->Release();
        }
    }
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
    T **operator&()
    {
        (!m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x6a, s_not_m_pt) && --*(volatile int *)0);
        return &m_pT;
    }
};

struct nel_file {
    virtual void f0();
    virtual int Release();
    virtual void f2();
    virtual void f3();
    virtual int Close();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual int Write(const char *s);
};

struct nel_fs {
    virtual int Open(const char *name, int mode, int flags, nel_file **f, int x);
};

nel_fs *nel_fs_get() __asm__("FUN_08170040");
int nel_media_dir(ustr *out, int vendor, int product) __asm__("FUN_08292200");
int nel_get_path(const ustr &p, std::string &s) __asm__("FUN_080b8820");

static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

void nel_log(const char *msg, const char *file, int line) __asm__("FUN_08275ce0");
void nel_log(const char *msg, const char *file, int line)
{
    ustr dir;
    nel_media_dir(&dir, 1, 1);
    std::string path;
    nel_get_path(dir, path);
    path += s_errors_log;
    NvPtr<nel_file> f;
    const char *name = path.c_str();
    { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
    if (__builtin_expect(NV_SUCCEEDED(nel_fs_get()->Open(name, 1, 3, &f, 0)), 0)) {
        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
        char ts[256];
        char out[4096];
        time_t t = time(0);
        struct tm *tm = localtime(&t);
        if (!(!(!(tm)))) { ts[0] = 0; } else { strcpy(ts, asctime(tm)); }
        if (ts[0])
            { ts[strlen(ts) - 1] = 0; }
        if (ts[0])
            { strcat(ts, s_dash); }
        sprintf(out, s_fmt, ts, msg, file, line);
        f->Write(out);
        { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
        f->Close();
    }
}

__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");
