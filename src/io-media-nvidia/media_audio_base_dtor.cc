/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN15CMediaAudioBaseD0Ev,_ZTv0_n20_N15CMediaAudioBaseD0Ev,_ZThn204_N15CMediaAudioBaseD0Ev,_ZThn200_N15CMediaAudioBaseD0Ev,_ZThn76_N15CMediaAudioBaseD0Ev,_ZThn72_N15CMediaAudioBaseD0Ev,_ZThn8_N15CMediaAudioBaseD0Ev -lsda=_ZN15CMediaAudioBaseD0Ev=d_0837b662 */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char nv_rc_expr[] __asm__("s_082ab930");
extern const char nv_rc_fmt[] __asm__("s_082ab954");
extern const char nv_rc_file[] __asm__("s_082ab974");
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

struct INvAudio {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void a0(), a1(), a2();
    };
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
    virtual void FixedKey();
};

struct CNvEvent {
    ~CNvEvent();
    int d[2];
};

struct CMediaAudioBase : INvRefCountImpl, CMedia, INvAudio::ICallback, CBuffersFixed::ICallback {
    CMediaAudioBase() {}
    ~CMediaAudioBase() {}
    virtual void f0() {}
    virtual void f1() {}
    virtual void m8() {}
    virtual void f3() {}
    virtual void f4() {}
    virtual void f5() {}
    virtual void f6() {}
    virtual void m14() {}
    virtual void f8() {}
    virtual void f9() {}
    virtual void f10() {}
    virtual void f11() {}
    virtual void f12() {}
    virtual void f13() {}
    virtual void f14() {}
    virtual void f15() {}
    virtual void f16() {}
    virtual void f17() {}
    char m_priv[0x66c];
    CBuffersFixed m_buffers;
    CNvEvent m_event;
    int m_798;
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN8INvAudio9ICallbackE, 0x082ab9e4 - 8");
__asm__(".set _ZTVN13CBuffersFixed9ICallbackE, 0x082ab9d0 - 8");
__asm__(".set _ZTV13CBuffersFixed, 0x082b0b10 - 8");
__asm__(".set _ZTV15CMediaAudioBase, 0x082ad784");
__asm__(".set _ZTT15CMediaAudioBase, 0x082ad8e8");
__asm__(".set _ZN6CMediaD2Ev, FUN_080e0c80");
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");
__asm__(".set _ZN8CNvEventD1Ev, FUN_081659a0");

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

__attribute__((section(".gnu.linkonce.t.media_audio_base_dtor"))) void media_audio_base_dtor(void *p)
{
    new (p) CMediaAudioBase;
}
