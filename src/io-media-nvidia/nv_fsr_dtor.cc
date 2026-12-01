/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fr_gthr_##x()
#include <string>
#include <stdio.h>
extern const char nv_rc_expr[] __asm__("s_082afae0");
extern const char nv_rc_fmt[] __asm__("s_082afb04");
extern const char nv_rc_file[] __asm__("s_082afb24");
#include "nv_demux_base.h"
#include <vector>

struct NvBuf : INvRefCount {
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
};

struct fsr_item {
    int x[4];
};

struct fsr_ab {
    long long x0;
    std::vector<long long> a;
    std::vector<long long> b;
};

struct fsr_state {
    fsr_ab ab;
    int x20;
    std::vector<unsigned int> c;
    std::vector<unsigned int> d;
    fsr_state() { reset(); }
    void reset() throw() __asm__("FUN_081a2840");
};

struct CFsReader : CDemuxBase, CBuffersFixed::ICallback {
    CBuffersFixed m_queue;
    NvPtr<NvBuf> m_xd8;
    int m_xdc;
    std::string m_name;
    int m_xe4;
    std::vector<fsr_item> m_items;
    NvPtr<NvBuf> m_xf4;
    fsr_state m_st;
    int m_x134;
    int m_x138;
    int m_x13c;
    int m_x140;
    int m_x144;
    int m_x148;
    int m_x14c;
    int m_x150;
    CFsReader();
    int Notify() { return d13(); }
    virtual void x0() {}
    virtual void x1() {}
    virtual void x2() {}
    virtual void x3() {}
    virtual void x4() {}
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN13CBuffersFixed9ICallbackE, 0x082ab9d0 - 8");
__asm__(".set _ZTV9CFsReader, 0x082b9928 - 24");
__asm__(".set _ZTT9CFsReader, 0x082b99f0");
__asm__(".set _ZN10CDemuxBaseC2Ev, FUN_080f6be0");
__asm__(".set _ZN10CDemuxBaseD2Ev, FUN_080f6fe0");
__asm__(".set _ZN13CBuffersFixedC1EPNS_9ICallbackEi, FUN_08106b40");
__asm__(".set _ZTV13CBuffersFixed, 0x082b0b10 - 8");
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");

inline CFsReader::CFsReader()
    : m_queue(this, 0x140), m_xdc(0), m_xe4(0), m_x134(0), m_x138(0), m_x13c(0), m_x140(0), m_x144(0),
      m_x148(0), m_x14c(0), m_x150(1)
{
}

__attribute__((section(".gnu.linkonce.t.fsr_dtor"))) void fsr_dtor(void *p)
{
    new (p) CFsReader;
}
