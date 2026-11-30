/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN15CNvmEncodeAudioC2Ev=d_0837b4b4,_ZN15CNvmEncodeAudioC1Ev=d_0837b4bc,_ZN15CNvmEncodeAudioD2Ev=d_0837b4c4,_ZN15CNvmEncodeAudioD1Ev=d_0837b4d0,_ZN15CNvmEncodeAudioD0Ev=d_0837b4dc */
/* asmtree-syms: _ZdlPv=0x08045420 fprintf=0x0804557c _Stderr=0x08380678 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char rc_expr[] __asm__("s_082a9e5c");
extern const char rc_fmt[] __asm__("s_082a9e80");
extern const char rc_file[] __asm__("s_082a9ea0");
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

struct INvmEncodeAudio : INvRefCount {
    virtual int f0() = 0;
    virtual int f1() = 0;
    virtual int f2() = 0;
    virtual int f3() = 0;
};

struct INvmSink {
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

struct fo_dev {
    int x[1123];
    fo_dev();
    ~fo_dev();
};

struct CNvmEncodeAudio : INvmEncodeAudio, INvRefCountImpl {
    fo_dev m_dev;
    INvmSink *m_sink;
    CNvmEncodeAudio();
    ~CNvmEncodeAudio();
    int AddRef();
    int Release();
    int f0();
    int f1();
    int f2();
    int f3();
};

__asm__(".set _ZTV11INvRefCount, 0x082a689c - 8");
__asm__(".set _ZTV15INvmEncodeAudio, 0x082a9efc - 8");
__asm__(".set _ZTV15CNvmEncodeAudio, 0x082a9dcc");
__asm__(".set _ZTT15CNvmEncodeAudio, 0x082a9e20");
__asm__(".set _ZN6fo_devC1Ev, FUN_08186500");
__asm__(".set _ZN6fo_devD1Ev, FUN_08186f00");
__asm__(".global FUN_080cfe00\n.set FUN_080cfe00, _ZN15CNvmEncodeAudioC2Ev\n"
        ".global FUN_080cffa0\n.set FUN_080cffa0, _ZN15CNvmEncodeAudioC1Ev\n"
        ".global FUN_080d0120\n.set FUN_080d0120, _ZN15CNvmEncodeAudioD2Ev\n"
        ".global FUN_080d0300\n.set FUN_080d0300, _ZN15CNvmEncodeAudioD1Ev\n"
        ".global FUN_080d04e0\n.set FUN_080d04e0, _ZN15CNvmEncodeAudioD0Ev");

CNvmEncodeAudio::CNvmEncodeAudio() : m_sink(0)
{
}

CNvmEncodeAudio::~CNvmEncodeAudio()
{
    if (m_sink)
        m_sink->Release();
}
