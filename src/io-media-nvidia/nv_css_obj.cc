/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct INvCss {
    virtual void p0() = 0, p1() = 0, p2() = 0, p3() = 0, p4() = 0, p5() = 0, p6() = 0, p7() = 0, p8() = 0,
        p9() = 0, p10() = 0, p11() = 0, p12() = 0, p13() = 0, p14() = 0, p15() = 0;
    virtual ~INvCss() {}
};

struct CNvUdf {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void p8() = 0;
    };
};

struct INvCssDev {
    virtual int AddRef();
    virtual int Release();
    virtual void d2(), d3(), d4();
    virtual int Close();
};

template <class T> struct NvPtr {
    T *m_pT;
    NvPtr() : m_pT(0) {}
    ~NvPtr() { Reset(); }
    void Reset()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->Release();
        }
    }
    T *operator->() { return m_pT; }
    operator T *() { return m_pT; }
};

struct CNvMutex {
    CNvMutex();
    ~CNvMutex();
    int m[4];
};

struct CNvCss : INvCss, CNvUdf::ICallback {
    CNvCss();
    virtual void p0(), p1(), p2(), p3(), p4(), p5(), p6(), p7(), p8(), p9(), p10(), p11(), p12(), p13(), p14(), p15();
    virtual ~CNvCss();
    char pad[0x810];
    void *m_818;
    int m_81c;
    NvPtr<INvCssDev> m_dev;
    int m_824;
    CNvMutex m_mutex;
};

__asm__(".set _ZTV6INvCss, 0x082a8c40 - 8");
__asm__(".set _ZTVN6CNvUdf9ICallbackE, 0x082a8c18 - 8");
__asm__(".set _ZTV6CNvCss, 0x082a8924 - 8");
__asm__(".set _ZN8CNvMutexC1Ev, FUN_08165320");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".global FUN_080c6fc0\n.set FUN_080c6fc0, _ZN6CNvCssC2Ev");
__asm__(".global FUN_080c70c0\n.set FUN_080c70c0, _ZN6CNvCssC1Ev");
__asm__(".global FUN_080c71c0\n.set FUN_080c71c0, _ZN6CNvCssD2Ev");
__asm__(".global FUN_080c7340\n.set FUN_080c7340, _ZN6CNvCssD1Ev");
__asm__(".global FUN_080c74c0\n.set FUN_080c74c0, _ZN6CNvCssD0Ev");

CNvCss::CNvCss() : m_818(0)
{
}

CNvCss::~CNvCss()
{
    if (m_dev) {
        m_dev->Close();
        m_dev.Reset();
    }
}
