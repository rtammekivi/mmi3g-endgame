/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 strlen=0x08045d20 _ZNSs6assignEPKcj=0x08044fe8 _ZNSsC1ERKSs=0x080451c8 _ZNSs6appendEPKcj=0x08045e70 _ZNSs6assignERKSs=0x080453e4 pthread_create=0x08045090 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 __cxa_call_unexpected=0x08045228 fprintf=0x0804557c */
#include <pthread.h>
#pragma weak pthread_create
static inline int gx_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gx_gthr_##x()
#include <string>

extern "C" int fprintf(void *f, const char *fmt, ...);

#define fr_stderr ((void *)0x08380678)
extern const char fr_s_assert[] __asm__("s_082b9604");
extern const char fr_s_nvptr[] __asm__("s_082b9624");
extern const char fr_s_pt[] __asm__("s_082b95fc");

static inline bool nv_failed(int r) { return r < 0; }

template<class T> struct NvPtr {
    T *m_pT;
    NvPtr() : m_pT(0) {}
    ~NvPtr() { Release(); }
    void Release()
        {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->Release();
        }
    }
    T **operator&()
        {
        (m_pT == 0) || (fprintf(fr_stderr, fr_s_assert, fr_s_nvptr, 0, fr_s_pt) && --*(volatile int *)0);
        return &m_pT;
    }
    T *operator->() const
        {
        T *p = m_pT;
        __builtin_expect(p != 0, 0) || (fprintf(fr_stderr, fr_s_assert, fr_s_nvptr, 133, fr_s_pt) && --*(volatile int *)p);
        return m_pT;
    }
};

typedef std::basic_string<unsigned short> FrWString;
template<> void FrWString::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> FrWString::size_type FrWString::_S_empty_rep_storage[4];
__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");

struct FrFileInfo {
    int x0;
    int x4;
};

struct FrFs {
    virtual int AddRef();
    virtual int Release();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int m5();
    virtual int m6();
    virtual int m7();
    virtual int m8();
    virtual int m9();
    virtual int m10();
    virtual int m11();
    virtual int IsDirectory(const char *path, int *yes);
    virtual int m12();
    virtual int m13();
    virtual int m14();
    virtual int m15();
    virtual int GetFileInfo(const FrWString &path, FrFileInfo *info);
};

int gv_dir_create(FrFs **out) __asm__("FUN_08231120");
FrWString * fr_from_utf8(FrWString *out, const char *s) __asm__("FUN_080b7640");

struct FrDir {
    virtual int m0();
    int FileInfo(const char *path, FrFileInfo *out) __asm__("FUN_0819be60");
    std::string root;
    std::string name;
    void *file;
    long long pos;
};

int FrDir::FileInfo(const char *path, FrFileInfo *out)
{
    int r;
    std::string s;
    if (path[0] != '/' && path[1] != ':')
        s = root + path;
    else
        s = path;
    FrWString w;
    fr_from_utf8(&w, s.c_str());
    NvPtr<FrFs> fs;
    r = gv_dir_create(&fs);
    if (nv_failed(r))
        return r;
    FrFileInfo info;
    if (__builtin_expect(nv_failed(fs->GetFileInfo(w, &info)), 0))
        return 0x80000046;
    *out = info;
    return 0;
}
