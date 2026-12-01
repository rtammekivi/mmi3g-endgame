/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN9CDemuxMp4D1Ev,_ZTv0_n20_N9CDemuxMp4D1Ev,_ZThn132_N9CDemuxMp4D1Ev,_ZThn128_N9CDemuxMp4D1Ev,_ZThn8_N9CDemuxMp4D1Ev,_ZN9CDemuxMp4D0Ev,_ZTv0_n20_N9CDemuxMp4D0Ev,_ZThn132_N9CDemuxMp4D0Ev,_ZThn128_N9CDemuxMp4D0Ev,_ZThn8_N9CDemuxMp4D0Ev,_ZThn128_N9CDemuxMp42m0Ev,_ZThn128_N9CDemuxMp42m1Ev,_ZThn132_N9CDemuxMp46NotifyEv,_ZN12CNv3gpParser9ICallbackD1Ev,_ZN12CNv3gpParser9ICallbackD0Ev -lsda=_ZN9CDemuxMp4D1Ev=d_0837bc80,_ZN9CDemuxMp4D0Ev=d_0837bc92 */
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

struct NvEsDmx {
    char d[0xf0];
    NvEsDmx();
    ~NvEsDmx();
};

struct NvEsInfo {
    char d[88];
    NvEsInfo();
    ~NvEsInfo();
};

struct CNv3gpParser {
    struct ICallback {
        inline virtual ~ICallback();
        virtual void m0() = 0;
        virtual void m1() = 0;
    };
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

struct CDemuxMp4 : CDemuxBase, CNv3gpParser::ICallback, CBuffersHeap::ICallback {
    int m_x88;
    NvEsDmx m_dmx;
    CBuffersHeap m_queue;
    int m_x1dc;
    int m_x1e0;
    NvPtr<NvBuf> m_ptr;
    int m_x1e8;
    int m_x1ec;
    int m_x1f0;
    int m_x1f4;
    int m_x1f8;
    long long m_x1fc;
    NvEsInfo m_info;
    CDemuxMp4();
    inline void m0();
    inline void m1();
    inline int Notify();
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN12CNv3gpParser9ICallbackE, 0x082aef68 - 8");
__asm__(".set _ZTVN12CBuffersHeap9ICallbackE, 0x082aec18 - 8");
__asm__(".set _ZTV9CDemuxMp4, 0x082aecb4 - 24");
__asm__(".set _ZTT9CDemuxMp4, 0x082aed88");
__asm__(".set _ZN10CDemuxBaseC2Ev, FUN_080f6be0");
__asm__(".set _ZN10CDemuxBaseD2Ev, FUN_080f6fe0");
__asm__(".set _ZN7NvEsDmxC1Ev, FUN_08120c40");
__asm__(".set _ZN7NvEsDmxD1Ev, FUN_08120da0");
__asm__(".set _ZN8NvEsInfoC1Ev, FUN_08120a40");
__asm__(".set _ZN8NvEsInfoD1Ev, FUN_08120b60");
__asm__(".set _ZTV12CBuffersHeap, 0x082b0af0");
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".set _ZN12CBuffersHeapC1EPNS_9ICallbackEii, FUN_08106dc0");
__asm__(".set _ZN9CDemuxMp42m0Ev, FUN_080ee680");
__asm__(".set _ZN9CDemuxMp42m1Ev, FUN_080ee6a0");
__asm__(".set _ZN9CDemuxMp46NotifyEv, FUN_080ee6e0");

inline CDemuxMp4::CDemuxMp4() : m_x88(0), m_queue(this, 0x140, 0), m_x1e8(0), m_x1ec(0), m_x1f0(0), m_x1f4(0), m_x1f8(0), m_x1fc(0)
{
}

inline void *operator new(unsigned int, void *p) throw() { return p; }

__attribute__((section(".gnu.linkonce.t.demux_mp4_dtor"))) void demux_mp4_dtor(void *p)
{
    new (p) CDemuxMp4;
}

inline void CDemuxMp4::m0()
{
}

inline void CDemuxMp4::m1()
{
}

inline int CDemuxMp4::Notify()
{
    return d13();
}

inline CNv3gpParser::ICallback::~ICallback()
{
}
