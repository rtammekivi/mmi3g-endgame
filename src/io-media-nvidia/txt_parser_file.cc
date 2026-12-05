/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 fprintf=0x0804557c _Znaj=0x08044fdc _ZdaPv=0x08045984 strlen=0x08045d20 */
#include <string.h>

extern "C" {
int fprintf(void *f, const char *fmt, ...);
}

extern const char s_m_pt[] __asm__("s_082c1380");
extern const char s_assert[] __asm__("s_082c1388");
extern const char s_nvptr_h[] __asm__("s_082c13a8");

#define NV_STDERR ((void *)0x08380678)

template <class T> struct NvPtr {
    T *m_pT;
    NvPtr() : m_pT(0) {}
    ~NvPtr()
    {
        if (m_pT) {
            T *p = m_pT;
            m_pT = 0;
            p->Release();
        }
    }
    T *operator->()
    {
        int p = (int)m_pT;
        (p) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)p);
        return m_pT;
    }
    T **operator&() { return &m_pT; }
    void Reset()
    {
        if (m_pT) {
            T *p = m_pT;
            m_pT = 0;
            p->Release();
        }
    }
};

template <class T> struct NvArrayPtr {
    T *m_p;
    NvArrayPtr(T *p) : m_p(p) {}
    ~NvArrayPtr()
    {
        if (m_p)
            delete[] m_p;
        m_p = 0;
    }
    operator T *() { return m_p; }
};

struct tpx_file {
    virtual void f0();
    virtual int Release();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual int Seek(int off, int a, int b);
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual int ReadAt(int n, int pos, char *buf, long long *got);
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
    virtual int ReadLine(char *buf, int n);
};

struct tpx_fs {
    virtual int Open(const char *name, int mode, int flags, tpx_file **f, int x);
};

tpx_fs *tpx_fs_get() __asm__("FUN_08170040");

struct tpx_events {
    virtual void e0();
    virtual void e1();
    virtual int Begin(const char *name);
    virtual int Line(const char *line);
    virtual int End(const char *name);
};

struct tpx_lock {
    int d[2];
    tpx_lock(void *m);
    ~tpx_lock();
};

struct tpx_parser {
    int m[2];
    tpx_events *v;
    int parse(const char *name);
};

static inline bool tpx_ok(int r)
{
    return r >= 0;
}

static inline bool tpx_failed(int r)
{
    return r < 0;
}

static inline bool tpx_ws(char c)
{
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

int tpx_parser::parse(const char *name)
{
    tpx_lock lock(this);
    if (name == 0)
        return 0x8000000e;
    if (v == 0)
        return 0x8000000a;
    NvPtr<tpx_file> f;
    if (tpx_fs_get()->Open(name, 1, 0, &f, 0) < 0)
        return 0x8000000f;
    char bom[4];
    long long got;
    if (f->ReadAt(4, 0, bom, &got) < 0)
        return 0x8000000f;
    if (bom[0] == (char)0xef && bom[1] == (char)0xbb && bom[2] == (char)0xbf) {
        if (f->Seek(3, 0, 0) < 0)
            return 0x8000000a;
    } else {
        if (bom[0] < 0 || bom[3] < 0)
            return 0x8000000a;
        if (f->Seek(0, 0, 0) < 0)
            return 0x8000000a;
    }
    if (v->Begin(name) < 0)
        return 0x8000000a;
    NvArrayPtr<char> buf(new char[8192]);
    while (tpx_ok(f->ReadLine(buf, 8192))) {
        char *p = buf;
        while (tpx_ws(*p))
            p++;
        int n = strlen(p);
        for (char *e = p + n; e--, n != 0 && tpx_ws(*e); n--)
            *e = 0;
        if (n != 0 && v->Line(p) < 0) {
            v->End(name);
            return 0x8000000a;
        }
    }
    f.Reset();
    if (__builtin_expect(tpx_failed(v->End(name)), 0))
        return 0x8000000a;
    return 0;
}

__asm__(".global FUN_08273720\n.set FUN_08273720, _ZN10tpx_parser5parseEPKc\n"
        ".set _ZN8tpx_lockC1EPv, FUN_08165640\n"
        ".set _ZN8tpx_lockD1Ev, FUN_08165740");
