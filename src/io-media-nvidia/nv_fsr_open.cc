/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNKSs7compareEPKc=0x080451bc _ZNSs6assignEPKcj=0x08044fe8 strlen=0x08045d20 _ZSt20__throw_out_of_rangePKc=0x08045cf0 fprintf=0x0804557c __divdi3_i4=0x08045630 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gx_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gx_gthr_##x()
#include <string>
#include <vector>
#include <stdio.h>

typedef std::basic_string<unsigned short> gx_ustr;
template<> void gx_ustr::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> gx_ustr::size_type gx_ustr::_S_empty_rep_storage[4];

gx_ustr *gx_from_utf8(gx_ustr *s, const char *c) __asm__("FUN_080b7640");
__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
        ".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");

extern const char s_assert[] __asm__("s_082b9ac4");
extern const char s_cdx_range[] __asm__("s_082b9b08");
extern const char s_m_pt[] __asm__("s_082b9b28");
extern const char s_nvptr_h[] __asm__("s_082b9b30");
#define NV_STDERR ((FILE *)0x08380678)

struct cd_track {
    int x0;
    int x4;
    int x8;
    int xc;
};

typedef std::vector<cd_track> fsr_items;
typedef std::vector<long long> fsr_vec8;
typedef std::vector<unsigned int> fsr_vec4;

template<> void fsr_vec8::_M_insert_aux(iterator pos, const long long &x);
template<> void fsr_vec4::_M_insert_aux(iterator pos, const unsigned int &x);
__asm__(".set _ZNSt6vectorI8cd_trackSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_081a5500\n"
        ".set _ZNSt6vectorIxSaIxEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPxS1_EERKx, FUN_081a5580\n"
        ".set _ZNSt6vectorIjSaIjEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPjS1_EERKj, FUN_081a56e0");

template <class T> static inline T &cdx_at(std::vector<T> &v, unsigned n)
{
    if (n >= v.size())
        std::__throw_out_of_range(s_cdx_range);
    return v[n];
}

template <class T> static inline T &cdx_at0(std::vector<T> &v)
{
    if (0 >= v.size())
        std::__throw_out_of_range(s_cdx_range);
    return v[0];
}

static inline bool NV_FAILED(int r) { return r < 0; }

struct fsr_file {
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual int Seek(int pos);
};

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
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

struct sv_vec;
struct gu_path {
    long open_file(fsr_file **out) __asm__("FUN_080a8b00");
    int read_tracks(fsr_items &v) __asm__("FUN_080a6e60");
};

int sv_get(sv_vec **p) __asm__("FUN_080acb00");
int sv_open(sv_vec *v, const gx_ustr &name, gu_path **out) __asm__("FUN_080ae3e0");

struct fsr_state {
    long long x0;
    fsr_vec8 a;
    fsr_vec8 b;
    unsigned int x20;
    fsr_vec4 c;
    fsr_vec4 d;
    void reset() throw() __asm__("FUN_081a2840");
};

typedef int nv_ai __attribute__((may_alias));
struct fsr_obj {
    virtual void v0();
    virtual void v1(), v2(), v3(), v4(), v5(), v6(), v7(), v8(), v9(), v10(), v11(), v12();
    virtual void v13(), v14(), v15(), v16(), v17(), v18(), v19(), v20(), v21(), v22(), v23(), v24();
    virtual int Start(int arg);
    char pad[0xe0 - 4];
    std::string m_name;
    gu_path *m_path;
    fsr_items m_items;
    NvPtr<fsr_file> m_file;
    fsr_state m_st;
    nv_ai m_x134;
    nv_ai m_x138;
    nv_ai m_x13c;
    nv_ai m_x140;
    nv_ai m_x144;
    nv_ai m_x148;
    nv_ai m_x14c;
    nv_ai m_x150;
    int open(const char *name, int arg);
};

__attribute__((section(".gnu.linkonce.t.fsr_erase"))) void fsr_erase(fsr_items *v)
{
    v->erase(v->begin(), v->end());
}

int fsr_obj::open(const char *name, int arg)
{
    int r;
    m_st.reset();
    if (m_name != name) {
        m_file.Release();
        m_items.erase(m_items.begin(), m_items.end());
        m_path = 0;
    }
    if (m_path == 0) {
        sv_vec *v;
        r = sv_get(&v);
        if (r < 0)
            return r;
        {
            gx_ustr s;
            gx_ustr *n = gx_from_utf8(&s, name);
            r = sv_open(v, *n, &m_path);
        }
        if (NV_FAILED(r))
            return r;
        m_name = name;
        r = m_path->read_tracks(m_items);
        if (NV_FAILED(r))
            return r;
        if (__builtin_expect(m_items.empty(), 0))
            return 0x80000018;
    }
    fsr_file **pp = &m_file.m_pT;
    if (*pp == 0) {
        r = m_path->open_file(pp);
        if (NV_FAILED(r))
            return r;
    }
    r = m_file->Seek(cdx_at(m_items, m_items.size() - 1).x8);
    if (r < 0)
        return r;
    for (fsr_items::iterator it = m_items.begin(); it != m_items.end(); ++it) {
        unsigned int pos = m_st.x20;
        unsigned int len = (it->x8 - it->x4) * 0x930;
        long long n = len / 4;
        long long dur = n * 90000 / 44100;
        long long t = m_st.x0;
        m_st.x0 = t + dur;
        m_st.a.push_back(t);
        m_st.b.push_back(dur);
        m_st.x20 += len;
        m_st.c.push_back(pos);
        m_st.d.push_back(len);
    }
    m_x134 = cdx_at0(m_items).x4 * 0x930;
    m_x138 = 0;
    r = Start(arg);
    if (NV_FAILED(r))
        return r;
    m_x144 = 0;
    m_x148 = 0;
    m_x14c = 0;
    m_x150 = 1;
    return 0;
}
__asm__(".global FUN_081a2f20\n.set FUN_081a2f20, _ZN7fsr_obj4openEPKci");
