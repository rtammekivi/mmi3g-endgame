/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char nv_rc_expr[] __asm__("s_082ad65c");
extern const char nv_rc_fmt[] __asm__("s_082ad680");
extern const char nv_rc_file[] __asm__("s_082ad6a0");
extern const char media_video_base_name[] __asm__("s_082ad6c0");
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
    CMedia(int stack, const char *name, int prio);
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

struct NvVEnt {
    int a, b, c;
};

struct NvPair {
    NvPair() : x0(0), x4(0) {}
    int x0, x4;
};

struct NvVReq {
    NvVReq();
    char pad[0x468];
};

int NvThreadPriority(int p) throw();
int nv_render_signal() throw();

struct CMediaVideoBase : INvRefCountImpl, CMedia, INvVideo::ICallback {
    CMediaVideoBase();
    ~CMediaVideoBase();
    virtual void f0(), f1(), f2(), f3(), f4(), f5(), f6(), f7(), f8(), f9(), f10(), f11(), f12(), f13(), f14(),
        f15(), f16(), f17(), f18(), f19(), f20(), f21(), f22();
    NvVEnt m_ent[87];
    NvPair m_4e0;
    int m_4e8, m_4ec;
    NvVReq m_req;
    int m_958, m_95c;
    int m_signal;
    int m_964, m_968, m_96c;
    int m_970, m_974, m_978;
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN8INvVideo9ICallbackE, 0x082ad71c - 8");
__asm__(".set _ZTV15CMediaVideoBase, 0x082ad4c4");
__asm__(".set _ZTT15CMediaVideoBase, 0x082ad624");
__asm__(".set _Z16NvThreadPriorityi, FUN_080a2900");
__asm__(".set _Z16nv_render_signalv, FUN_08162ea0");
__asm__(".set _ZN6CMediaC2EiPKci, FUN_080e0740");
__asm__(".set _ZN6CMediaD2Ev, FUN_080e0c80");
__asm__(".set _ZN6NvVReqC1Ev, FUN_080de5a0");
__asm__(".global FUN_080dcca0\n.set FUN_080dcca0, _ZN15CMediaVideoBaseC2Ev");
__asm__(".global FUN_080dcee0\n.set FUN_080dcee0, _ZN15CMediaVideoBaseC1Ev");
__asm__(".global FUN_080dd140\n.set FUN_080dd140, _ZN15CMediaVideoBaseD2Ev");
__asm__(".global FUN_080dd300\n.set FUN_080dd300, _ZN15CMediaVideoBaseD1Ev");
__asm__(".global FUN_080dd4c0\n.set FUN_080dd4c0, _ZN15CMediaVideoBaseD0Ev");

CMediaVideoBase::CMediaVideoBase()
    : CMedia(0x100, media_video_base_name, NvThreadPriority(1)), m_signal(nv_render_signal()),
      m_964(0), m_968(0), m_96c(0)
{
    for (unsigned i = 0; i < 87; i++) {
        m_ent[i].a = 0;
        m_ent[i].b = 0;
        m_ent[i].c = 0;
    }
    m_ent[19].a = 64;
}

CMediaVideoBase::~CMediaVideoBase()
{
}
