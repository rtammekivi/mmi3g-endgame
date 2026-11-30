/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= */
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

struct CDemuxAc3 : CDemuxBase, CBuffersHeap::ICallback {
    int m_x84;
    FqEv m_ev;
    NvPtr<NvBuf> m_ptr;
    int m_xa4[2];
    int m_xac;
    int m_xb0;
    int m_xb4;
    int m_xb8;
    CBuffersHeap m_queue;
    int m_x11c[18];
    CDemuxAc3();
    int Notify();
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN12CBuffersHeap9ICallbackE, 0x082aec18 - 8");
__asm__(".set _ZTV9CDemuxAc3, 0x082b0940 - 24");
__asm__(".set _ZTT9CDemuxAc3, 0x082b09f4");
__asm__(".set _ZN10CDemuxBaseC2Ev, FUN_080f6be0");
__asm__(".set _ZN10CDemuxBaseD2Ev, FUN_080f6fe0");
__asm__(".set _ZN4FqEvC1Ev, FUN_0819ab40");
__asm__(".set _ZN4FqEvD1Ev, FUN_0819b1a0");
__asm__(".set _ZN12CBuffersHeapC1EPNS_9ICallbackEii, FUN_08106dc0");
__asm__(".global FUN_08103fc0\n.set FUN_08103fc0, _ZN9CDemuxAc3C2Ev");
__asm__(".global FUN_08104140\n.set FUN_08104140, _ZN9CDemuxAc3C1Ev");

CDemuxAc3::CDemuxAc3() : m_xac(0), m_xb0(0), m_xb4(0), m_xb8(1), m_queue(this, 0x140, 1)
{
}
