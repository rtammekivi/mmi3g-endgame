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

struct CNvSectorFile {
    int x[11];
    CNvSectorFile();
    ~CNvSectorFile();
};

struct CDemuxCdda : CDemuxBase, CBuffersFixed::ICallback {
    int m_x84;
    CNvSectorFile m_file;
    NvPtr<NvBuf> m_ptr;
    int m_xb8[2];
    int m_xc0;
    int m_xc4;
    int m_xc8;
    int m_xcc;
    int m_xd0;
    CBuffersFixed m_queue;
    CDemuxCdda();
    int Notify();
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN13CBuffersFixed9ICallbackE, 0x082ab9d0 - 8");
__asm__(".set _ZTV10CDemuxCdda, 0x082af73c - 24");
__asm__(".set _ZTT10CDemuxCdda, 0x082af7f0");
__asm__(".set _ZN10CDemuxBaseC2Ev, FUN_080f6be0");
__asm__(".set _ZN10CDemuxBaseD2Ev, FUN_080f6fe0");
__asm__(".set _ZN13CNvSectorFileC1Ev, FUN_0819d720");
__asm__(".set _ZN13CNvSectorFileD1Ev, FUN_0819d8c0");
__asm__(".set _ZN13CBuffersFixedC1EPNS_9ICallbackEi, FUN_08106b40");
__asm__(".global FUN_080f3ae0\n.set FUN_080f3ae0, _ZN10CDemuxCddaC2Ev");
__asm__(".global FUN_080f3c60\n.set FUN_080f3c60, _ZN10CDemuxCddaC1Ev");

CDemuxCdda::CDemuxCdda() : m_xc0(0), m_xc4(0), m_xc8(0), m_xcc(0), m_xd0(1), m_queue(this, 0x140)
{
}
