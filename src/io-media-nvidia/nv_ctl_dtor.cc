/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN6CNvCtlD0Ev,_ZTv0_n20_N6CNvCtlD0Ev,_ZThn12_N6CNvCtlD0Ev,_ZThn4_N6CNvCtlD0Ev -lsda=_ZN6CNvCtlD0Ev=d_0837b47c */
/* asmtree-syms: _ZdlPv=0x08045420 fprintf=0x0804557c _Stderr=0x08380678 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char rc_expr[] __asm__("s_082a9c94");
extern const char rc_fmt[] __asm__("s_082a9cb8");
extern const char rc_file[] __asm__("s_082a9cd8");
extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];

#define NV_ASSERT(c, s, l) ((c) || (fprintf(_Stderr, rc_fmt, rc_file, l, s) && --*(volatile int *)0))

struct INvRefCount {
    virtual int AddRef() = 0;
    virtual int Release() = 0;
    virtual ~INvRefCount() {}
};

struct INvRefCountImpl : virtual INvRefCount {
    unsigned m_ulRefCount;
    INvRefCountImpl() : m_ulRefCount(1) {}
    ~INvRefCountImpl() { NV_ASSERT(m_ulRefCount == 0, rc_expr, 134); }
};

struct INvCtl : INvRefCount {
    virtual int f0() { return 0; }
    virtual int f1() { return 0; }
    virtual int f2() { return 0; }
    virtual int f3() { return 0; }
    virtual int Close() { return 0; }
};

struct INvCtlSink {
    virtual int g0() { return 0; }
    virtual int g1() { return 0; }
    virtual int g2() { return 0; }
    virtual ~INvCtlSink() {}
};

struct EncAudioSource {
    int x[18];
    EncAudioSource();
    ~EncAudioSource();
};

struct CNvCtl : INvCtl, INvRefCountImpl, INvCtlSink {
    int m_active;
    void *m_sink;
    EncAudioSource m_source;
    CNvCtl() {}
    int AddRef() { return 0; }
    int Release() { return 0; }
    int f0() { return 0; }
    int f1() { return 0; }
    int f2() { return 0; }
    int f3() { return 0; }
    int Close() { return 0; }
    int g0() { return 0; }
    int g1() { return 0; }
    int g2() { return 0; }
};

__asm__(".global FUN_080cf840\n.set FUN_080cf840, _ZN6CNvCtlD0Ev");
__asm__(".set _ZTV11INvRefCount, 0x082a689c - 8");
__asm__(".set _ZTV6INvCtl, 0x082a9d5c - 8");
__asm__(".set _ZTV10INvCtlSink, 0x082a9d40 - 8");
__asm__(".set _ZTV6CNvCtl, 0x082a9be4 - 12");
__asm__(".set _ZTT6CNvCtl, 0x082a9c58");
__asm__(".set _ZN14EncAudioSourceC1Ev, FUN_080e2860");
__asm__(".set _ZN14EncAudioSourceD1Ev, FUN_080e2980");

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

__attribute__((section(".gnu.linkonce.t.nv_ctl_dtor"))) void nv_ctl_dtor(void *p)
{
    new (p) CNvCtl;
}
