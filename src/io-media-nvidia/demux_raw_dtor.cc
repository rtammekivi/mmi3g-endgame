/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN9CDemuxRawD1Ev,_ZTv0_n20_N9CDemuxRawD1Ev,_ZThn132_N9CDemuxRawD1Ev,_ZThn128_N9CDemuxRawD1Ev,_ZThn8_N9CDemuxRawD1Ev,_ZN9CDemuxRawD0Ev,_ZTv0_n20_N9CDemuxRawD0Ev,_ZThn132_N9CDemuxRawD0Ev,_ZThn128_N9CDemuxRawD0Ev,_ZThn8_N9CDemuxRawD0Ev -lsda=_ZN9CDemuxRawD1Ev=d_0837bb40,_ZN9CDemuxRawD0Ev=d_0837bb52 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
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

struct FqEv {
    int x[6];
    FqEv();
    ~FqEv();
};

struct CDisc {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void m0() = 0;
        virtual void m1() = 0;
        virtual void m2() = 0;
        virtual void m3() = 0;
        virtual void m4() = 0;
    };
    CDisc(ICallback *cb, int a, int b);
    ~CDisc();
    char pad[0x1f4];
};

struct INvH264decCallbacks {
    virtual void h0() = 0;
    virtual void h1() = 0;
    virtual void h2() {}
    virtual void h3() {}
    virtual void h4() {}
    virtual void h5() {}
    virtual void h6() {}
    virtual void h7() {}
    virtual void h8() {}
    virtual void h9() {}
    virtual void h10() {}
    virtual void h11() {}
    virtual void h12() {}
    virtual void h13() {}
    virtual void h14() {}
    virtual void h15() = 0;
    virtual void h16() {}
    virtual void h17() {}
    virtual void h18() {}
    virtual void h19() {}
    virtual void h20() {}
    virtual ~INvH264decCallbacks() {}
};

struct CNvEvent {
    CNvEvent(int manual, int set);
    ~CNvEvent();
    int x[2];
};

struct IRawSink {
    virtual void v0(), v1(), v2(), v3(), v4(), v5(), v6(), v7(), v8(), v9(), v10(), v11(), v12(), v13(), v14();
    virtual void Release();
};

struct RawPtr {
    IRawSink *m_p;
    RawPtr() : m_p(0) {}
    ~RawPtr()
    {
        if (m_p)
            m_p->Release();
        m_p = 0;
    }
};

struct CDemuxRaw : CDemuxBase, CDisc::ICallback, INvH264decCallbacks {
    int m_x88;
    CDisc m_disc;
    FqEv m_ev;
    std::string m_name;
    int m_x29c;
    int m_x2a0;
    int m_x2a4;
    int m_x2a8;
    int m_x2ac;
    int m_x2b0;
    float m_x2b4;
    float m_x2b8;
    int m_x2bc;
    char m_x2c0;
    int m_x2c4;
    int m_x2c8;
    int m_x2cc;
    int m_x2d0;
    char m_x2d4;
    int m_x2d8;
    int m_x2dc;
    RawPtr m_sink;
    CNvEvent m_event;
    CDemuxRaw();
    inline void m0();
    inline void m1();
    inline void m2();
    inline void m3();
    inline void m4();
    inline void h0();
    inline void h1();
    inline void h2();
    inline void h15();
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN5CDisc9ICallbackE, 0x082ae54c - 8");
__asm__(".set _ZTV19INvH264decCallbacks, 0x082ae4e8 - 8");
__asm__(".set _ZTV9CDemuxRaw, 0x082ae1ac - 24");
__asm__(".set _ZTT9CDemuxRaw, 0x082ae2f4");
__asm__(".set _ZN10CDemuxBaseC2Ev, FUN_080f6be0");
__asm__(".set _ZN10CDemuxBaseD2Ev, FUN_080f6fe0");
__asm__(".set _ZN5CDiscC1EPNS_9ICallbackEii, FUN_0819ffa0");
__asm__(".set _ZN5CDiscD1Ev, FUN_081a0500");
__asm__(".set _ZN4FqEvC1Ev, FUN_0819ab40");
__asm__(".set _ZN4FqEvD1Ev, FUN_0819b1a0");
__asm__(".set _ZN8CNvEventC1Eii, FUN_081658c0");
__asm__(".set _ZN8CNvEventD1Ev, FUN_081659a0");

inline CDemuxRaw::CDemuxRaw()
    : m_disc(this, 0x140, 0x800), m_x29c(0), m_x2a0(0), m_x2a4(0), m_x2a8(0), m_x2ac(0), m_x2b0(0), m_x2b4(0),
      m_x2b8(0), m_x2bc(0), m_x2c0(0), m_x2c4(0), m_x2c8(0), m_x2cc(0), m_x2d0(0), m_x2d4(0), m_x2dc(0),
      m_event(0, 0)
{
}

__attribute__((section(".gnu.linkonce.t.demux_raw_dtor"))) void demux_raw_dtor(void *p)
{
    new (p) CDemuxRaw;
}

inline void CDemuxRaw::m0()
{
}

inline void CDemuxRaw::m1()
{
}

inline void CDemuxRaw::m2()
{
}

inline void CDemuxRaw::m3()
{
}

inline void CDemuxRaw::m4()
{
}

inline void CDemuxRaw::h0()
{
}

inline void CDemuxRaw::h1()
{
}

inline void CDemuxRaw::h2()
{
}

inline void CDemuxRaw::h15()
{
}
