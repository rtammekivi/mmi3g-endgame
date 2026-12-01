/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN9CDemuxDtsD1Ev,_ZTv0_n20_N9CDemuxDtsD1Ev,_ZThn128_N9CDemuxDtsD1Ev,_ZThn8_N9CDemuxDtsD1Ev,_ZN9CDemuxDtsD0Ev,_ZTv0_n20_N9CDemuxDtsD0Ev,_ZThn128_N9CDemuxDtsD0Ev,_ZThn8_N9CDemuxDtsD0Ev,_ZThn128_N9CDemuxDts6NotifyEv -lsda=_ZN9CDemuxDtsD1Ev=d_0837bd80,_ZN9CDemuxDtsD0Ev=d_0837bd8e */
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

struct CNvMutex {
    int d[2];
    CNvMutex();
    ~CNvMutex();
};

struct FqEv {
    int x[6];
    FqEv();
    ~FqEv();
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

struct CDemuxDts : CDemuxBase, CBuffersHeap::ICallback {
    int m_x84;
    FqEv m_ev;
    NvPtr<NvBuf> m_ptr;
    int m_xa4[5];
    CBuffersHeap m_queue;
    int m_x118[24];
    CDemuxDts();
    inline int Notify();
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN12CBuffersHeap9ICallbackE, 0x082aec18 - 8");
__asm__(".set _ZTV9CDemuxDts, 0x082af58c - 24");
__asm__(".set _ZTT9CDemuxDts, 0x082af640");
__asm__(".set _ZN10CDemuxBaseC2Ev, FUN_080f6be0");
__asm__(".set _ZN10CDemuxBaseD2Ev, FUN_080f6fe0");
__asm__(".set _ZN4FqEvC1Ev, FUN_0819ab40");
__asm__(".set _ZN4FqEvD1Ev, FUN_0819b1a0");
__asm__(".set _ZTV12CBuffersHeap, 0x082b0af0");
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".set _ZN12CBuffersHeapC1EPNS_9ICallbackEii, FUN_08106dc0");
__asm__(".set _ZN9CDemuxDts6NotifyEv, FUN_080f3100");

inline CDemuxDts::CDemuxDts() : m_queue(this, 0x140, 1)
{
}

inline void *operator new(unsigned int, void *p) throw() { return p; }

__attribute__((section(".gnu.linkonce.t.demux_dts_dtor"))) void demux_dts_dtor(void *p)
{
    new (p) CDemuxDts;
}

inline int CDemuxDts::Notify()
{
    return d13();
}
