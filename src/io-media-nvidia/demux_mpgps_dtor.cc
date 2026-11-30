/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN11CDemuxMpgPsD1Ev,_ZTv0_n20_N11CDemuxMpgPsD1Ev,_ZThn132_N11CDemuxMpgPsD1Ev,_ZThn128_N11CDemuxMpgPsD1Ev,_ZThn8_N11CDemuxMpgPsD1Ev,_ZN11CDemuxMpgPsD0Ev,_ZTv0_n20_N11CDemuxMpgPsD0Ev,_ZThn132_N11CDemuxMpgPsD0Ev,_ZThn128_N11CDemuxMpgPsD0Ev,_ZThn8_N11CDemuxMpgPsD0Ev,_ZThn132_N11CDemuxMpgPs6NotifyEv,_ZThn128_N11CDemuxMpgPs2m0Ev,_ZThn128_N11CDemuxMpgPs2m1Ev,_ZThn128_N11CDemuxMpgPs2m2Ev,_ZThn128_N11CDemuxMpgPs2m3Ev -lsda=_ZN11CDemuxMpgPsD1Ev=d_0837bc0c,_ZN11CDemuxMpgPsD0Ev=d_0837bc22 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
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

struct CNvMpegPsParser {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void m0() = 0;
        virtual void m1() = 0;
        virtual void m2() = 0;
        virtual void m3() = 0;
        virtual void m4() = 0;
        virtual void m5() {}
        virtual void m6() {}
        virtual void m7() {}
        virtual void m8() {}
        virtual void m9() {}
        virtual void m10() {}
        virtual void m11() = 0;
    };
    CNvMpegPsParser();
    ~CNvMpegPsParser();
    virtual void key();
    char pad[0xc00];
};

struct CNvMutex {
    int d[2];
    CNvMutex();
    ~CNvMutex();
};

struct CBuffersHeap : CBuffers {
    struct ICallback {
        virtual ~ICallback() {}
        virtual int Notify() = 0;
    };
    CBuffersHeap(ICallback *cb, int size, int n);
    virtual void HeapKey();
    int b;
    CNvMutex mutex;
};

struct CDemuxMpgPs : CDemuxBase, CNvMpegPsParser::ICallback, CBuffersHeap::ICallback {
    int m_x88;
    CNvMpegPsParser m_parser;
    FqEv m_ev;
    std::string m_name;
    CBuffersHeap m_queue;
    int m_xd0c;
    int m_xd10;
    NvPtr<NvBuf> m_ptr;
    int m_xd18[27];
    int m_xd84;
    int m_xd88;
    int m_xd8c;
    long long m_xd90;
    long long m_xd98;
    long long m_xda0;
    int m_xda8;
    CDemuxMpgPs();
    inline int Notify();
    inline void m0();
    inline void m1();
    inline void m2();
    inline void m3();
    inline void m4();
    inline void m5();
    inline void m6();
    inline void m7();
    inline void m8();
    inline void m9();
    inline void m10();
    inline void m11();
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN15CNvMpegPsParser9ICallbackE, 0x082aebd8 - 8");
__asm__(".set _ZTVN12CBuffersHeap9ICallbackE, 0x082aec18 - 8");
__asm__(".set _ZTV11CDemuxMpgPs, 0x082ae92c - 24");
__asm__(".set _ZTT11CDemuxMpgPs, 0x082aea50");
__asm__(".set _ZN10CDemuxBaseC2Ev, FUN_080f6be0");
__asm__(".set _ZN10CDemuxBaseD2Ev, FUN_080f6fe0");
__asm__(".set _ZN15CNvMpegPsParserC1Ev, FUN_081223c0");
__asm__(".set _ZN15CNvMpegPsParserD1Ev, FUN_081224e0");
__asm__(".set _ZN4FqEvC1Ev, FUN_0819ab40");
__asm__(".set _ZN4FqEvD1Ev, FUN_0819b1a0");
__asm__(".set _ZN12CBuffersHeapC1EPNS_9ICallbackEii, FUN_08106dc0");
__asm__(".set _ZTV12CBuffersHeap, 0x082b0af0");
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".set _ZN11CDemuxMpgPs6NotifyEv, FUN_080ebde0");
__asm__(".set _ZN11CDemuxMpgPs2m0Ev, FUN_080ebe00");
__asm__(".set _ZN11CDemuxMpgPs2m1Ev, FUN_080ebe20");
__asm__(".set _ZN11CDemuxMpgPs2m2Ev, FUN_080ec000");
__asm__(".set _ZN11CDemuxMpgPs2m3Ev, FUN_080ebfa0");

inline CDemuxMpgPs::CDemuxMpgPs()
    : m_queue(this, 0x140, 1), m_xd84(0), m_xd88(1), m_xd8c(0), m_xd90(0x8000000000000000LL), m_xd98(0), m_xda0(0),
      m_xda8(0)
{
}

__attribute__((section(".gnu.linkonce.t.demux_mpgps_dtor"))) void demux_mpgps_dtor(void *p)
{
    new (p) CDemuxMpgPs;
}

inline int CDemuxMpgPs::Notify()
{
    return d13();
}

inline void CDemuxMpgPs::m0()
{
}

inline void CDemuxMpgPs::m1()
{
}

inline void CDemuxMpgPs::m3()
{
}

inline void CDemuxMpgPs::m2()
{
}

inline void CDemuxMpgPs::m4()
{
}

inline void CDemuxMpgPs::m5()
{
}

inline void CDemuxMpgPs::m6()
{
}

inline void CDemuxMpgPs::m7()
{
}

inline void CDemuxMpgPs::m8()
{
}

inline void CDemuxMpgPs::m9()
{
}

inline void CDemuxMpgPs::m10()
{
}

inline void CDemuxMpgPs::m11()
{
}
