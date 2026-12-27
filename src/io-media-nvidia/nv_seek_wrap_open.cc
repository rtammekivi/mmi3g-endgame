/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 strlen=0x08045d20 _ZNSs6assignEPKcj=0x08044fe8 _ZNSsC1ERKSs=0x080451c8 _ZNSs6appendEPKcj=0x08045e70 _ZNSs6assignERKSs=0x080453e4 pthread_create=0x08045090 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 __cxa_call_unexpected=0x08045228 fprintf=0x0804557c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 _ZNSsC1EPKcRKSaIcE=0x08045a74 _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gx_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gx_gthr_##x()
#include <string>

typedef std::basic_string<unsigned short> FrWString;
template<> void FrWString::_Rep::_M_destroy(const std::allocator<unsigned short> &) throw();
template<> FrWString::size_type FrWString::_S_empty_rep_storage[4];
__asm__(".set _ZNSbItSt11char_traitsItESaItEE20_S_empty_rep_storageE, d_083807e8\n"
".set _ZNSbItSt11char_traitsItESaItEE4_Rep10_M_destroyERKS1_, FUN_08063618");

static inline bool nv_failed(int r) { return r < 0; }

struct FrSink {
    virtual int Open(const char *name, const char *path);
    virtual int Release();
    virtual int Start(int a, int b);
    virtual int m3();
    virtual int IsSupported();
    virtual int Prepare();
    virtual int OpenRaw(const char *path, int a);
};

struct FrBase {
    int x0;
};

struct sv_vec {
    int MountedOn(const FrWString &path, FrWString &rest) __asm__("FUN_080a8fa0");
};

const char *fr_base_name(FrBase *b) __asm__("FUN_0819cd80");
int sv_get(sv_vec **p) __asm__("FUN_080acb00");
FrWString *fr_from_utf8(FrWString *out, const char *s) __asm__("FUN_080b7640");
int gu_get_path(const FrWString *o, std::string &s) __asm__("FUN_080b8820");

struct FrWrap {
    int x0;
    FrBase base;
    char pad[20];
    FrSink *sink;
    int active;
    int Open(unsigned char mode, int b) __asm__("FUN_08199120");
};

int fr_wrap_zero(FrWrap *p) __asm__("FUN_0819a420");

int FrWrap::Open(unsigned char mode, int b)
{
    active = 0;
    sv_vec *v;
    int r = sv_get(&v);
    if (nv_failed(r))
        return r;
    FrWString path;
    fr_from_utf8(&path, fr_base_name(&base));
    FrWString rest;
    r = v->MountedOn(path, rest);
    if (nv_failed(r))
        return 0;
    std::string s;
    gu_get_path(&rest, s);
    r = sink->Open(fr_base_name(&base), s.c_str());
    if (nv_failed(r))
        return 0;
    if (sink->IsSupported() == 0) {
        sink->Release();
        return 0;
    }
    r = sink->Start(mode, b);
    if (nv_failed(r)) {
        sink->Release();
        return r;
    }
    r = sink->Prepare();
    if (nv_failed(r)) {
        sink->Release();
        return r;
    }
    active = 1;
    return 0;
}

int fr_wrap_zero(FrWrap *p)
{
    return 0;
}

int fr_wrap_open_ext(FrWrap *p, int a, const char *ext) __asm__("FUN_0819a440");
int fr_wrap_open_ext(FrWrap *p, int a, const char *ext)
{
    if (p->active) {
        std::string s(fr_base_name(&p->base));
        s += ext;
        int r = p->sink->OpenRaw(s.c_str(), a);
        return r;
    }
    return 0;
}
