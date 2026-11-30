/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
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

struct FqEv {
    int x[6];
    FqEv();
    ~FqEv();
};

struct CNvAviParser {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void m0() {}
        virtual void m1() {}
        virtual void m2() {}
        virtual void m3() {}
        virtual void m4() {}
        virtual void m5() {}
        virtual void m6() {}
        virtual void m7() {}
    };
    CNvAviParser();
    ~CNvAviParser();
    virtual void key();
    char pad[0x990];
};

struct CBuffersHeap : CBuffers {
    struct ICallback {
        virtual ~ICallback() {}
        virtual int Notify() = 0;
    };
    CBuffersHeap(ICallback *cb, int size, int n);
    virtual void HeapKey();
    int a;
    int b;
    int mutex[2];
};

struct CDemuxAvi : CDemuxBase, CNvAviParser::ICallback, CBuffersHeap::ICallback {
    int m_x88;
    CNvAviParser m_parser;
    FqEv m_ev;
    std::string m_name;
    CBuffersHeap m_queue;
    int m_xaa0;
    NvPtr<NvBuf> m_ptr;
    NvPtr<NvBuf> m_ptr2;
    int m_xaac[2];
    long long m_step;
    int m_xabc[147];
    CDemuxAvi();
    int Notify();
    void m0();
    void m1();
    void m2();
    void m3();
    void m4();
    void m5();
    void m6();
    void m7();
    virtual void x();
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN12CNvAviParser9ICallbackE, 0x082b1dfc - 8");
__asm__(".set _ZTVN12CBuffersHeap9ICallbackE, 0x082aec18 - 8");
__asm__(".set _ZTV9CDemuxAvi, 0x082b0018 - 24");
__asm__(".set _ZTT9CDemuxAvi, 0x082b0120");
__asm__(".set _ZN10CDemuxBaseC2Ev, FUN_080f6be0");
__asm__(".set _ZN10CDemuxBaseD2Ev, FUN_080f6fe0");
__asm__(".set _ZN12CNvAviParserC1Ev, FUN_08113cc0");
__asm__(".set _ZN12CNvAviParserD1Ev, FUN_08113d00");
__asm__(".set _ZN4FqEvC1Ev, FUN_0819ab40");
__asm__(".set _ZN4FqEvD1Ev, FUN_0819b1a0");
__asm__(".set _ZN12CBuffersHeapC1EPNS_9ICallbackEii, FUN_08106dc0");
__asm__(".global FUN_080f8000\n.set FUN_080f8000, _ZN9CDemuxAviC2Ev");
__asm__(".global FUN_080f8360\n.set FUN_080f8360, _ZN9CDemuxAviC1Ev");

CDemuxAvi::CDemuxAvi() : m_queue(this, 0x140, 1), m_step(0)
{
}
