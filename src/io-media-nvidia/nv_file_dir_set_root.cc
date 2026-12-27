/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 strlen=0x08045d20 _ZNSs6assignEPKcj=0x08044fe8 _ZNSs6appendEjc=0x08045810 _ZNSs12_M_leak_hardEv=0x08045af8 _ZSt20__throw_out_of_rangePKc=0x08045cf0 fprintf=0x0804557c */
#include <string>

extern "C" int fprintf(void *f, const char *fmt, ...);

#define fr_stderr ((void *)0x08380678)
extern const char fr_s_assert[] __asm__("s_082b9604");
extern const char fr_s_nvptr[] __asm__("s_082b9624");
extern const char fr_s_pt[] __asm__("s_082b95fc");
extern const char fr_s_at[] __asm__("s_082b963c");
extern const char fr_s_empty[] __asm__("s_082b9650");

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
        __builtin_expect(p != 0, 0) || (fprintf(fr_stderr, fr_s_assert, fr_s_nvptr, 133, fr_s_pt) && --*(volatile int *)0);
        return m_pT;
    }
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
};

int gv_dir_create(FrFs **out) __asm__("FUN_08231120");

static inline char &fr_at(std::string &s, unsigned int n)
{
    if (n >= s.size())
        std::__throw_out_of_range(fr_s_at);
    return s[n];
}

struct FrDir {
    virtual int m0();
    std::string root;
    std::string name;
    void *file;
    long long pos;
};

int fr_dir_set_root(FrDir *d, const char *path) __asm__("FUN_0819b8e0");
int fr_dir_set_root(FrDir *d, const char *path)
{
    if (path == 0)
        path = fr_s_empty;
    NvPtr<FrFs> fs;
    int r = gv_dir_create(&fs);
    if (nv_failed(r))
        return r;
    int yes = 0;
    fs->IsDirectory(path, &yes);
    if (__builtin_expect(yes == 0, 0))
        return 0x8000000b;
    d->root = path;
    if (fr_at(d->root, d->root.size() - 1) != '/')
        d->root += '/';
    d->pos = 0;
    return 0;
}
