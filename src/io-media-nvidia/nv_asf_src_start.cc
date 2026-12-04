/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <map>
#include <vector>

extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];
extern const char nv_ptr_expr[] __asm__("s_082b0578");
extern const char nv_ptr_fmt[] __asm__("s_082b0534");
extern const char nv_ptr_file[] __asm__("s_082b0580");

#define NV_ASSERT(c, s, l) ((c) || (fprintf(_Stderr, nv_ptr_fmt, nv_ptr_file, l, s) && --*(volatile int *)0))

static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

struct INvRefCount {
    virtual int AddRef() = 0;
    virtual int Release() = 0;
    virtual ~INvRefCount() {}
};

namespace INvFile {
struct IHandle : INvRefCount {
    virtual int h0() = 0;
    virtual int h1() = 0;
    virtual int h2() = 0;
    virtual int h3() = 0;
    virtual int h4() = 0;
    virtual int h5() = 0;
    virtual int h6() = 0;
    virtual int h7() = 0;
    virtual int h8() = 0;
    virtual int h9() = 0;
    virtual int h10() = 0;
    virtual int h11() = 0;
    virtual int h12() = 0;
    virtual int h13() = 0;
    virtual int h14() = 0;
    virtual int h15() = 0;
    virtual int h16() = 0;
    virtual int h17() = 0;
    virtual int h18() = 0;
    virtual int h19() = 0;
    virtual int h20() = 0;
    virtual int h21() = 0;
    virtual int h22() = 0;
    virtual int h23() = 0;
    virtual int h24() = 0;
    virtual int h25() = 0;
    virtual int h26() = 0;
    virtual int h27() = 0;
    virtual int h28() = 0;
    virtual int h29() = 0;
    virtual int h30() = 0;
};
}

struct NvGuid {
    unsigned d1;
    unsigned short d2;
    unsigned short d3;
    unsigned char d4[8];
    NvGuid(const NvGuid &g);
    bool operator==(NvGuid g) const;
};
__asm__(".set _ZN6NvGuidC1ERKS_, FUN_08183d40");
__asm__(".set _ZNK6NvGuideqES_, FUN_08183d60");

extern const NvGuid nv_asf_drm_guid __asm__("d_082c52d8");

struct NvDrmItem {
    NvGuid id;
    int x10;
    unsigned char *data;
};

struct NvDrmInfo {
    int x0;
    unsigned short w4;
    unsigned short w6;
    unsigned short w8;
    std::vector<NvDrmItem> items;
    unsigned char key[16];
};

struct INvDrmFile : virtual INvFile::IHandle {
    virtual int d0() = 0;
    virtual int GetInfo(NvDrmInfo **info) = 0;
};

template <class T> struct NvPtr {
    T *m_pT;
    NvPtr() : m_pT(0) {}
    ~NvPtr()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->Release();
        }
    }
    operator T *() { return m_pT; }
    T **operator&()
    {
        NV_ASSERT(m_pT == 0, nv_ptr_expr, 0x86);
        return &m_pT;
    }
    T *operator->()
    {
        NV_ASSERT(m_pT, nv_ptr_expr, 0x85);
        return m_pT;
    }
};

int nv_drm_open(int x, INvDrmFile **p, int n) __asm__("FUN_08183ca0");

struct NvQuad {
    int x0;
    int x4;
    int x8;
    int x12;
    NvQuad();
};
__asm__(".set _ZN6NvQuadC1Ev, FUN_080de720");

struct NvEncC {
    int x0;
    NvEncC();
};
__asm__(".set _ZN6NvEncCC1Ev, FUN_080e0380");

struct NvAvConf {
    char pad0[0x430];
    NvQuad q;
    char pad440[0x4c8 - 0x440];
    NvEncC enc;
    char pad4cc[0x51c - 0x4cc];
};

typedef std::map<unsigned, NvAvConf> NvAvMap;
__asm__(".set _ZNSt22_Rb_tree_base_iterator12_M_incrementEv, FUN_08103a00");

struct NvAes {
    char d[4];
};
int nv_aes_set_key(NvAes *a, const unsigned char *key, unsigned bits) __asm__("FUN_08183e60");

struct FqEv {
    int x[6];
};
int nv_ev_start(FqEv *e, int x, int a, int b) __asm__("FUN_0819bc60");
int nv_ev_dur(FqEv *e, int x, unsigned long long *d) __asm__("FUN_0819be60");
int nv_ev_attach(FqEv *e, INvFile::IHandle *f) __asm__("FUN_0819bbe0");

struct NvAsfSrc {
    void *vt;
    char pad4[0x260];
    FqEv ev;
    unsigned long long dur;
    char pad284[0x31c - 0x284];
    NvAvMap map;
    char pad328[0x36c - 0x328];
    NvAes aes;
};

int nv_asf_src_parse(NvAsfSrc *s) __asm__("FUN_080fbea0");

int nv_asf_src_start(NvAsfSrc *s, int x) __asm__("FUN_080fae00");
int nv_asf_src_start(NvAsfSrc *const s, int x)
{
    int r = nv_ev_start(&s->ev, x, 0, 0);
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = nv_ev_dur(&s->ev, x, &s->dur);
    if (NV_FAILED(r))
        return r;
    r = nv_asf_src_parse(s);
    if (NV_SUCCEEDED(r))
        return 0;
    if (r != (int)0x80000022)
        return r;
    NvPtr<INvDrmFile> drm;
    r = nv_drm_open(x, &drm, 1);
    if (r == (int)0x8000000a)
        return 0x80000022;
    if (NV_FAILED(r))
        return r;
    NvDrmInfo *info;
    r = drm->GetInfo(&info);
    if (NV_FAILED(r))
        return r;
    r = nv_ev_attach(&s->ev, drm);
    if (NV_FAILED(r))
        return r;
    r = nv_aes_set_key(&s->aes, info->key, 0x80);
    if (NV_FAILED(r))
        return r;
    r = nv_asf_src_parse(s);
    if (NV_FAILED(r))
        return r;
    NvQuad q;
    if (info->w4 <= 100)
        q.x0 = 0;
    else if (info->w4 <= 300)
        q.x0 = 1;
    else
        q.x0 = 2;
    if (info->w8 > 100 && info->w4 <= 200)
        q.x4 = 1;
    else
        q.x4 = 0;
    for (std::vector<NvDrmItem>::iterator it = info->items.begin(); it != info->items.end(); ++it)
        if (it->id == nv_asf_drm_guid) {
            q.x8 = 1;
            q.x12 = *it->data;
        }
    NvEncC e;
    if (info->w6 <= 100)
        e.x0 = 0;
    else if (info->w6 <= 300)
        e.x0 = 1;
    else
        e.x0 = 0;
    for (NvAvMap::iterator i = s->map.begin(); i != s->map.end(); ++i) {
        i->second.q = q;
        i->second.enc = e;
    }
    return 0;
}
