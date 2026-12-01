/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN9CDemuxWavD1Ev,_ZTv0_n20_N9CDemuxWavD1Ev,_ZThn128_N9CDemuxWavD1Ev,_ZThn8_N9CDemuxWavD1Ev,_ZN9CDemuxWavD0Ev,_ZTv0_n20_N9CDemuxWavD0Ev,_ZThn128_N9CDemuxWavD0Ev,_ZThn8_N9CDemuxWavD0Ev,_ZThn128_N9CDemuxWav6NotifyEv -lsda=_ZN9CDemuxWavD1Ev=d_0837baec,_ZN9CDemuxWavD0Ev=d_0837baf8 */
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

struct CNvParse {
    virtual ~CNvParse() {}
    virtual void ParseKey();
};

struct CNvStreamDevice : CNvParse {
    CNvStreamDevice(int mode);
    virtual void DeviceKey();
    int x[7];
};

struct FqEv {
    int x[6];
    FqEv();
    ~FqEv();
};

struct CDemuxWav : CDemuxBase, CBuffersFixed::ICallback {
    int m_x84;
    CNvStreamDevice m_dev;
    FqEv m_ev;
    NvPtr<NvBuf> m_ptr;
    int m_xc4[12];
    CBuffersFixed m_queue;
    CDemuxWav();
    inline int Notify();
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN13CBuffersFixed9ICallbackE, 0x082ab9d0 - 8");
__asm__(".set _ZTV9CDemuxWav, 0x082adf70 - 24");
__asm__(".set _ZTT9CDemuxWav, 0x082ae024");
__asm__(".set _ZN10CDemuxBaseC2Ev, FUN_080f6be0");
__asm__(".set _ZN10CDemuxBaseD2Ev, FUN_080f6fe0");
__asm__(".set _ZTV8CNvParse, 0x082b836c - 8");
__asm__(".set _ZTV15CNvStreamDevice, 0x082b94e4 - 8");
__asm__(".set _ZN15CNvStreamDeviceC1Ei, FUN_081986a0");
__asm__(".set _ZN4FqEvC1Ev, FUN_0819ab40");
__asm__(".set _ZN4FqEvD1Ev, FUN_0819b1a0");
__asm__(".set _ZTV13CBuffersFixed, 0x082b0b10 - 8");
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");
__asm__(".set _ZN13CBuffersFixedC1EPNS_9ICallbackEi, FUN_08106b40");
__asm__(".set _ZN9CDemuxWav6NotifyEv, FUN_080e58a0");

inline CDemuxWav::CDemuxWav() : m_dev(1), m_queue(this, 0x140)
{
}

inline void *operator new(unsigned int, void *p) throw() { return p; }

__attribute__((section(".gnu.linkonce.t.demux_wav_dtor"))) void demux_wav_dtor(void *p)
{
    new (p) CDemuxWav;
}

inline int CDemuxWav::Notify()
{
    return d13();
}
