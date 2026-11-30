/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char nv_rc_expr[] __asm__("s_082ad65c");
extern const char nv_rc_fmt[] __asm__("s_082ad680");
extern const char nv_rc_file[] __asm__("s_082ad6a0");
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

struct CNvThread {
    virtual ~CNvThread();
    virtual void t0(), t1(), t2(), t3(), t4(), t5(), t6(), t7(), t8(), t9(), t10(), t11();
    char pad[60];
};

struct INvAvSync {
    struct ICallback {
        virtual ~ICallback();
        virtual void c0(), c1();
    };
};

struct INvmBuffer;

template <class T, unsigned N> struct CNvQueue {
    struct ICallback {
        virtual ~ICallback();
        virtual void q0(), q1();
    };
};

struct CMedia : CNvThread, INvAvSync::ICallback, CNvQueue<INvmBuffer *, 1>::ICallback {
    ~CMedia();
    virtual void m0(), m1(), m2(), m3(), m4(), m5(), m6(), m7(), m8(), m9(), m10(), m11(), m12(), m13(), m14(),
        m15(), m16(), m17(), m18(), m19(), m20();
    char pad[120];
};

struct INvVideo {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void v0(), v1();
    };
};

struct CMediaVideoBase : INvRefCountImpl, CMedia, INvVideo::ICallback {
    ~CMediaVideoBase();
    virtual void f0(), f1(), f2(), f3(), f4(), f5(), f6(), f7(), f8(), f9(), f10(), f11(), f12(), f13(), f14(),
        f15(), f16(), f17(), f18(), f19(), f20(), f21(), f22();
    char m_priv[0x97c - 0xcc];
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN8INvVideo9ICallbackE, 0x082ad71c - 8");
__asm__(".set _ZTV15CMediaVideoBase, 0x082ad4c4");
__asm__(".set _ZTT15CMediaVideoBase, 0x082ad624");
__asm__(".set _ZN6CMediaD2Ev, FUN_080e0c80");
__asm__(".global FUN_080dd140\n.set FUN_080dd140, _ZN15CMediaVideoBaseD2Ev");
__asm__(".global FUN_080dd300\n.set FUN_080dd300, _ZN15CMediaVideoBaseD1Ev");
__asm__(".global FUN_080dd4c0\n.set FUN_080dd4c0, _ZN15CMediaVideoBaseD0Ev");

CMediaVideoBase::~CMediaVideoBase()
{
}
