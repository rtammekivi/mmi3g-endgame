/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char nv_rc_expr[] __asm__("s_082adc78");
extern const char nv_rc_fmt[] __asm__("s_082adc9c");
extern const char nv_rc_file[] __asm__("s_082adcbc");
extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];

#define NV_ASSERT(c, s, l) ((c) || (fprintf(_Stderr, nv_rc_fmt, nv_rc_file, l, s) && --*(volatile int *)0))

struct INvRefCount {
    virtual int AddRef() = 0;
    virtual int Release() = 0;
    virtual ~INvRefCount() {}
};

struct INvRefCountImpl : virtual INvRefCount {
    unsigned m_ulRefCount;
    INvRefCountImpl() : m_ulRefCount(1) {}
    ~INvRefCountImpl() { NV_ASSERT(m_ulRefCount == 0, nv_rc_expr, 134); }
    int AddRef();
    int Release();
};

struct CBuffers {
    virtual ~CBuffers();
    char pad[0x50];
};

struct CBuffersFixed : CBuffers {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void b0();
    };
    CBuffersFixed(ICallback *cb, int n);
    virtual void FixedKey();
};

struct CNvEvent {
    CNvEvent(int a, int b);
    ~CNvEvent();
    int d[2];
};

struct EncAudioInfo {
    int a, b, c, d;
    EncAudioInfo() : a(0), b(0), c(1), d(0) {}
};

struct CEncodeAudioBase : INvRefCountImpl, CBuffersFixed::ICallback {
    CEncodeAudioBase();
    virtual void Open(), Close(), Start(), Stop(), SetInfo(), Get();
    virtual void b0();
    int m_owner;
    EncAudioInfo m_info;
    CBuffersFixed m_queue;
    CNvEvent m_sync;
};

__asm__(".set _ZTV11INvRefCount, 0x082a689c - 8");
__asm__(".set _ZTVN13CBuffersFixed9ICallbackE, 0x082ab9d0 - 8");
__asm__(".set _ZTV13CBuffersFixed, 0x082b0b10 - 8");
__asm__(".set _ZTV16CEncodeAudioBase, 0x082adbe8");
__asm__(".set _ZTT16CEncodeAudioBase, 0x082adc40");
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");
__asm__(".set _ZN13CBuffersFixedC1EPNS_9ICallbackEi, FUN_08106b40");
__asm__(".set _ZN8CNvEventC1Eii, FUN_081658c0");
__asm__(".global FUN_080e2d60\n.set FUN_080e2d60, _ZN16CEncodeAudioBaseC2Ev");
__asm__(".global FUN_080e2f20\n.set FUN_080e2f20, _ZN16CEncodeAudioBaseC1Ev");

CEncodeAudioBase::CEncodeAudioBase() : m_queue(this, 8), m_sync(0, 0)
{
}
