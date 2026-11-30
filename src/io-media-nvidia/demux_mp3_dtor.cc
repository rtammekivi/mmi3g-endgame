/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN9CDemuxMp3D1Ev,_ZTv0_n20_N9CDemuxMp3D1Ev,_ZThn128_N9CDemuxMp3D1Ev,_ZThn8_N9CDemuxMp3D1Ev,_ZN9CDemuxMp3D0Ev,_ZTv0_n20_N9CDemuxMp3D0Ev,_ZThn128_N9CDemuxMp3D0Ev,_ZThn8_N9CDemuxMp3D0Ev,_ZThn128_N9CDemuxMp36NotifyEv -lsda=_ZN9CDemuxMp3D1Ev=d_0837bcd4,_ZN9CDemuxMp3D0Ev=d_0837bce2 */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 getenv=0x08045198 atoi=0x08045ca8 _ZdaPv=0x08045984 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char nv_rc_expr[] __asm__("s_082afae0");
extern const char nv_rc_fmt[] __asm__("s_082afb04");
extern const char nv_rc_file[] __asm__("s_082afb24");
#include "nv_demux_base.h"
extern "C" char *getenv(const char *name);
extern "C" int atoi(const char *s);
void operator delete[](void *p) throw();
extern const char s_retry_env[] __asm__("s_082af1e4");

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

struct NvMp3Stat {
    int x[7];
    char *buf;
    NvMp3Stat() : buf(0) {}
    ~NvMp3Stat()
    {
        if (buf)
            delete[] buf;
        buf = 0;
    }
};

struct CDemuxMp3 : CDemuxBase, CBuffersHeap::ICallback {
    int m_x84;
    CNvStreamDevice m_dev;
    FqEv m_ev;
    NvPtr<NvBuf> m_ptr;
    int m_xa4[12];
    int m_xf4;
    int m_xf8;
    int m_xfc;
    int m_x100;
    int m_x104;
    int m_retry;
    CBuffersHeap m_queue;
    int m_x16c[21];
    NvMp3Stat m_stat;
    CDemuxMp3();
    inline int Notify();
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN12CBuffersHeap9ICallbackE, 0x082aec18 - 8");
__asm__(".set _ZTV9CDemuxMp3, 0x082af250 - 24");
__asm__(".set _ZTT9CDemuxMp3, 0x082af304");
__asm__(".set _ZN10CDemuxBaseC2Ev, FUN_080f6be0");
__asm__(".set _ZN10CDemuxBaseD2Ev, FUN_080f6fe0");
__asm__(".set _ZTV8CNvParse, 0x082b836c - 8");
__asm__(".set _ZTV15CNvStreamDevice, 0x082b94e4 - 8");
__asm__(".set _ZN15CNvStreamDeviceC1Ei, FUN_081986a0");
__asm__(".set _ZN4FqEvC1Ev, FUN_0819ab40");
__asm__(".set _ZN4FqEvD1Ev, FUN_0819b1a0");
__asm__(".set _ZTV12CBuffersHeap, 0x082b0af0");
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".set _ZN12CBuffersHeapC1EPNS_9ICallbackEii, FUN_08106dc0");
__asm__(".set _ZN9CDemuxMp36NotifyEv, FUN_080f01a0");

inline CDemuxMp3::CDemuxMp3() : m_dev(0), m_xf4(0), m_xf8(0), m_xfc(0), m_x100(1), m_x104(0), m_retry(0), m_queue(this, 0x140, 1)
{
    const char *e = getenv(s_retry_env);

    if (e)
        m_retry = atoi(e);
    else
        m_retry = 5;
}

inline void *operator new(unsigned int, void *p) throw() { return p; }

__attribute__((section(".gnu.linkonce.t.demux_mp3_dtor"))) void demux_mp3_dtor(void *p)
{
    new (p) CDemuxMp3;
}

inline int CDemuxMp3::Notify()
{
    return d13();
}
