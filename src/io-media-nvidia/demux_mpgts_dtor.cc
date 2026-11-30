/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN11CDemuxMpgTsD1Ev,_ZTv0_n20_N11CDemuxMpgTsD1Ev,_ZThn136_N11CDemuxMpgTsD1Ev,_ZThn132_N11CDemuxMpgTsD1Ev,_ZThn128_N11CDemuxMpgTsD1Ev,_ZThn8_N11CDemuxMpgTsD1Ev,_ZN11CDemuxMpgTsD0Ev,_ZTv0_n20_N11CDemuxMpgTsD0Ev,_ZThn136_N11CDemuxMpgTsD0Ev,_ZThn132_N11CDemuxMpgTsD0Ev,_ZThn128_N11CDemuxMpgTsD0Ev,_ZThn8_N11CDemuxMpgTsD0Ev,_ZThn136_N11CDemuxMpgTs6NotifyEv,_ZThn132_N11CDemuxMpgTs6NotifyEv -lsda=_ZN11CDemuxMpgTsD1Ev=d_0837bbc4,_ZN11CDemuxMpgTsD0Ev=d_0837bbd2 */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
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

struct INvTransportParserCallback {
    virtual void p0() = 0;
    virtual void p1() = 0;
    virtual void p2() = 0;
    virtual void p3() = 0;
    virtual void p4() = 0;
    virtual void p5() = 0;
    virtual void p6() = 0;
    virtual void p7() = 0;
    virtual void p8() = 0;
    virtual void p9() = 0;
    virtual void p10() = 0;
    virtual void p11() = 0;
    virtual ~INvTransportParserCallback() {}
};

struct CBuffersReference {
    struct ICallback {
        virtual ~ICallback() {}
        virtual int Notify() = 0;
    };
};

struct CDemuxMpgTs : CDemuxBase, INvTransportParserCallback, CBuffersFixed::ICallback, CBuffersReference::ICallback {
    int m_x8c;
    int m_x90;
    FqEv m_ev;
    int m_xac[49];
    CBuffersFixed m_queue;
    NvPtr<NvBuf> m_ptr;
    NvPtr<NvBuf> m_ptr2;
    int m_x1cc[18];
    CDemuxMpgTs();
    inline int Notify();
    void p0() {}
    void p1() {}
    void p2() {}
    void p3() {}
    void p4() {}
    void p5() {}
    void p6() {}
    void p7() {}
    void p8() {}
    void p9() {}
    void p10() {}
    void p11() {}
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV26INvTransportParserCallback, 0x082ae878 - 8");
__asm__(".set _ZTVN13CBuffersFixed9ICallbackE, 0x082ab9d0 - 8");
__asm__(".set _ZTVN17CBuffersReference9ICallbackE, 0x082ae8b8 - 8");
__asm__(".set _ZTV11CDemuxMpgTs, 0x082ae5bc - 24");
__asm__(".set _ZTT11CDemuxMpgTs, 0x082ae6f4");
__asm__(".set _ZN10CDemuxBaseC2Ev, FUN_080f6be0");
__asm__(".set _ZN10CDemuxBaseD2Ev, FUN_080f6fe0");
__asm__(".set _ZN4FqEvC1Ev, FUN_0819ab40");
__asm__(".set _ZN4FqEvD1Ev, FUN_0819b1a0");
__asm__(".set _ZN13CBuffersFixedC1EPNS_9ICallbackEi, FUN_08106b40");
__asm__(".set _ZTV13CBuffersFixed, 0x082b0b10 - 8");
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");
__asm__(".set _ZN11CDemuxMpgTs6NotifyEv, FUN_080e9a60");

inline CDemuxMpgTs::CDemuxMpgTs() : m_x90(0), m_queue(this, 0x140)
{
}

inline void *operator new(unsigned int, void *p) throw() { return p; }

__attribute__((section(".gnu.linkonce.t.demux_mpgts_dtor"))) void demux_mpgts_dtor(void *p)
{
    new (p) CDemuxMpgTs;
}

inline int CDemuxMpgTs::Notify()
{
    return d13();
}
