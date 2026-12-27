/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 strlen=0x08045d20 strrchr=0x080454f8 strncmp=0x0804572c strcmp=0x08045a50 _ZNSsC1ERKSsjj=0x08045b4c _ZNSs6assignEPKcj=0x08044fe8 _ZNSsC1ERKSs=0x080451c8 _ZNSs6appendEPKcj=0x08045e70 _ZNSs6assignERKSs=0x080453e4 pthread_create=0x08045090 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 __cxa_call_unexpected=0x08045228 fprintf=0x0804557c */
#include <pthread.h>
#pragma weak pthread_create
static inline int gx_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gx_gthr_##x()
#include <string>
#include <vector>
#include <string.h>

extern "C" int fprintf(void *f, const char *fmt, ...);

#define fr_stderr ((void *)0x08380678)
extern const char fr_s_pt[] __asm__("s_082b9768");
extern const char fr_s_assert[] __asm__("s_082b9770");
extern const char fr_s_nvptr[] __asm__("s_082b9790");
extern const char fr_s_track[] __asm__("s_082b97ac");
extern const char fr_s_cda[] __asm__("s_082b97b4");

typedef std::basic_string<unsigned short> FrWString;
template<> void FrWString::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> FrWString::size_type FrWString::_S_empty_rep_storage[4];
__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");

static inline bool nv_failed(int r) { return r < 0; }

static inline bool isd(char c) { return c >= '0' && c <= '9'; }

static inline int two(const char *q) { int n = (*q++ - '0') * 10; return n + (*q - '0'); }
static inline int two2(const char *&q) { return (*q++ - '0') * 10 + (*q - '0'); }

struct FrSfDev {
    virtual int AddRef();
    virtual int Release();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int Seek(int sector);
};

template<class T> struct NvPtr {
    T *m_pT;
    T *operator->() const
        {
        T *p = m_pT;
        __builtin_expect(p != 0, 0) || (fprintf(fr_stderr, fr_s_assert, fr_s_nvptr, 133, fr_s_pt) && --*(volatile int *)p);
        return m_pT;
    }
};

struct FrTrack {
    int x0;
    int start;
    int end;
    int x12;
};

struct sv_vec;

struct gu_path {
    long open_file(FrSfDev **out) __asm__("FUN_080a8b00");
    long read_tracks(std::vector<FrTrack> &v) __asm__("FUN_080a6e60");
};

int sv_get(sv_vec **p) __asm__("FUN_080acb00");
int sv_open(sv_vec *v, const FrWString &name, gu_path **out) __asm__("FUN_080ae3e0");
FrWString *fr_from_utf8(FrWString *out, const char *s) __asm__("FUN_080b7640");

struct FrSf {
    virtual int m0();
    gu_path *path;
    std::vector<FrTrack> tracks;
    NvPtr<FrSfDev> dev;
    int x24;
    int track;
    unsigned size;
    unsigned start;
    unsigned pos;
    int Prepare(const char *name) __asm__("FUN_0819de60");
};

int FrSf::Prepare(const char *name)
{
    int r;
    std::string s;
    std::string dir;
    s = name;
    const char *p = strrchr(s.c_str(), '/');
    if (p == 0)
        return 0x80000019;
    if (__builtin_expect(strncmp(p, fr_s_track, 6) != 0, 0))
        return 0x80000019;
    if (p[6] < '0' || p[6] > '9' || p[7] < '0' || p[7] > '9' || strcmp(p + 8, fr_s_cda) != 0)
        return 0x80000019;
    dir = s.substr(0, p - s.c_str());
    if (path == 0) {
        FrWString w;
        fr_from_utf8(&w, dir.c_str());
        sv_vec *v;
        r = sv_get(&v);
        if (nv_failed(r))
            return r;
        r = sv_open(v, w, &path);
        if (nv_failed(r))
            return r;
        r = path->read_tracks(tracks);
        if (nv_failed(r))
            return r;
        if (__builtin_expect(tracks.empty(), 0))
            return 0x80000018;
    }
    FrSfDev **pp = &dev.m_pT;
    if (*pp == 0) {
        r = path->open_file(pp);
        if (nv_failed(r))
            return r;
    }
    r = dev->Seek(tracks[tracks.size() - 1].end);
    if (nv_failed(r))
        return r;
    unsigned n = (p[6] - '0') * 10 + (p[7] - '0');
    if (__builtin_expect(n >= tracks.size(), 0))
        return 0x80000019;
    track = n;
    size = (tracks[n].end - tracks[n].start) * 2352;
    start = tracks[n].start * 2352;
    pos = 0;
    return 0;
}
