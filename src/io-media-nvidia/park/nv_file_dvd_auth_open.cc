/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN8CFileDvd4OpenEPKchi=d_0837d0c4 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 getenv=0x08045198 atoi=0x08045ca8 clock_gettime=0x08044fac puts=0x080452ac fprintf=0x0804557c _Znaj=0x08044fdc atexit=0x08045b1c _ZNSs6assignEPKcj=0x08044fe8 strlen=0x08045d20 _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gx_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gx_gthr_##x()
#include <string>
#include <map>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

typedef std::basic_string<unsigned short> gx_ustr;
template<> void gx_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> gx_ustr::size_type gx_ustr::_S_empty_rep_storage[4];

gx_ustr *gx_from_utf8(gx_ustr *s, const char *c) __asm__("FUN_080b7640");
__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");

struct fq_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern fq_trace fq_trace_obj __asm__("d_083807ac");
extern char fq_trace_guard __asm__("d_0838079c");

extern "C" void *_Znaj(unsigned int n);
void fq_trace_print(fq_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void fq_trace_tcf(void) __asm__("FUN_08197ce0");

struct fq_place {
};
inline void *operator new(unsigned int, void *p, fq_place) { return p; }

struct NvTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf(new char[0x2000]) {}
};

static inline fq_trace *fq_trace_get(void)
{
    if (__builtin_expect(fq_trace_guard == 0, 0)) {
        new (&fq_trace_obj, fq_place()) NvTraceInit;
        fq_trace_guard = 1;
        atexit(fq_trace_tcf);
    }
    return &fq_trace_obj;
}

static inline bool FQ_FAILED(int r) { return r < 0; }

extern const char fq_s_m_pt[] __asm__("s_082b939c");
extern const char fq_s_assert[] __asm__("s_082b93a4");
extern const char fq_s_nvptr_h[] __asm__("s_082b93c4");
extern const char s_retry_timeout[] __asm__("s_082b934c");
extern const char s_retrying[] __asm__("s_082b9364");
extern const char s_clk_stop[] __asm__("s_082b9384");
extern const char s_clk_start[] __asm__("s_082b93dc");

#define FQ_STDERR ((FILE *)0x08380678)

struct sv_vec;
struct gu_fd_file;
struct gu_path {
    long open_file(gu_fd_file **out);
};
__asm__(".set _ZN7gu_path9open_fileEPP10gu_fd_file, FUN_080a8b00");

int sv_get(sv_vec **p) __asm__("FUN_080acb00");
int sv_open(sv_vec *v, const gx_ustr &name, gu_path **out) __asm__("FUN_080ae3e0");

struct IFile {
    virtual ~IFile() {}
    virtual int f0(const char *path) = 0;
};

struct UdfInfo;

struct CNvUdf {
    struct ICallback {
        virtual ~ICallback() {}
        virtual int p8() = 0;
    };
    int ReadVds(UdfInfo *info);
    char d[0x48];
};
__asm__(".set _ZN6CNvUdf7ReadVdsEP7UdfInfo, FUN_0817fe60");

struct INvRc {
    virtual int AddRef() = 0;
    virtual int Release() = 0;
    virtual void m2() = 0;
    virtual void m3() = 0;
    virtual void m4() = 0;
    virtual void m5() = 0;
    virtual void m6() = 0;
    virtual void m7() = 0;
    virtual void m8() = 0;
    virtual void m9() = 0;
    virtual void SetCss(int on) = 0;
};

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(FQ_STDERR, fq_s_assert, fq_s_nvptr_h, 0x85, fq_s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
    void Release()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->Release();
        }
    }
};

struct DvdCss {
    virtual int Open(int a, const char *path) = 0;
    virtual int Close() = 0;
    virtual int Auth(unsigned char layer, int x) = 0;
    virtual void m3() = 0;
    virtual int IsProtected() = 0;
    virtual int GetKeys() = 0;
    virtual void m6() = 0;
    virtual void m7() = 0;
    virtual void m8() = 0;
    virtual void m9() = 0;
    virtual void m10() = 0;
    virtual void m11() = 0;
    virtual void m12() = 0;
    virtual int CanRetry() throw() = 0;
};

struct DvdEntry {
    char d[288 - 4];
};

struct UdfInfo {
    int x;
};

class CFileDvd : public IFile, CNvUdf::ICallback {
public:
    int f0(const char *path);
    int p8();
    int Open(const char *path, unsigned char layer, int x);

private:
    DvdCss *m_css;
    std::string m_path;
    NvPtr<INvRc> m_x10;
    NvPtr<INvRc> m_x14;
    gu_path *m_x18;
    int m_x1c;
    int m_x20[2];
    long long m_x28;
    std::map<int, DvdEntry> m_map;
    CNvUdf m_udf;
    int m_x84;
    UdfInfo m_info;
};

__asm__(".set _ZNSt8_Rb_treeIiSt4pairIKi8DvdEntryESt10_Select1stIS3_ESt4lessIiESaIS3_EE8_M_eraseEPSt13_Rb_tree_nodeIS3_E, FUN_08197da0");
__asm__(".global FUN_081961c0\n.set FUN_081961c0, _ZN8CFileDvd4OpenEPKchi");

int CFileDvd::Open(const char *path, unsigned char layer, int x)
{
    int r;
    const char *e = getenv(s_retry_timeout);
    unsigned timeout = 30;
    if (e)
        timeout = atoi(e);
    if (m_x18 == 0) {
        sv_vec *v;
        r = sv_get(&v);
        if (FQ_FAILED(r))
            return r;
        {
            gx_ustr s;
            gx_ustr *n = gx_from_utf8(&s, path);
            r = sv_open(v, *n, &m_x18);
        }
        if (__builtin_expect(r < 0, 1))
            return r;
    }
    NvPtr<INvRc> &f = m_x14;
    if (f.m_pT == 0) {
        r = m_x18->open_file((gu_fd_file **)&f.m_pT);
        if (__builtin_expect(r < 0, 1))
            return r;
    }
    m_x28 = 0;
    m_map.clear();
    m_path = path;
    m_x1c = 0;
    struct timespec t0, t1;
    if (clock_gettime(CLOCK_REALTIME, &t0) == -1)
        puts(s_clk_start);
    for (;;) {
        r = m_css->Open(0, m_path.c_str());
        if (FQ_FAILED(r))
            goto out;
        if (!m_css->IsProtected()) {
            if (m_css->CanRetry()) {
            } else {
                m_css->Close();
                goto out;
            }
        } else {
            r = m_css->Auth(layer, x);
            if (FQ_FAILED(r)) {
                if (!m_css->CanRetry())
                    return r;
            } else {
                r = m_css->GetKeys();
                if (!FQ_FAILED(r))
                    break;
                if (!m_css->CanRetry())
                    return r;
            }
        }
        m_css->Close();
        if (clock_gettime(CLOCK_REALTIME, &t1) == -1)
            puts(s_clk_stop);
        if ((unsigned)(t1.tv_sec - t0.tv_sec) > timeout)
            return 0x8000000a;
        fq_trace_print(fq_trace_get(), 1, s_retrying);
    }
    m_x1c = 1;
out:
    {
        INvRc *p = m_x14.operator->();
        typedef void (*fp_t)(INvRc *, int);
        fp_t fn = (*(fp_t **)p)[10];
        fn(p, m_x1c);
    }
    r = m_udf.ReadVds(&m_info);
    if (r != 0) {
        m_x14.Release();
        return r;
    }
    return 0;
}
