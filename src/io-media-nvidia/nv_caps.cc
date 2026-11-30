/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct INvCaps {
    virtual int Get() = 0;
    virtual ~INvCaps() {}
};

struct CNvMutex {
    CNvMutex();
    ~CNvMutex();
    int m[4];
};

struct CNvCaps : INvCaps {
    CNvCaps();
    virtual int Get();
    virtual ~CNvCaps();
    int m_a;
    int m_b;
    CNvMutex m_mutex;
};

__asm__(".set _ZTV7INvCaps, 0x082a69f8 - 8");
__asm__(".set _ZTV7CNvCaps, 0x082a6908 - 8");
__asm__(".set _ZN8CNvMutexC1Ev, FUN_08165320");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".global FUN_080b0260\n.set FUN_080b0260, _ZN7CNvCapsC2Ev");
__asm__(".global FUN_080b0320\n.set FUN_080b0320, _ZN7CNvCapsC1Ev");
__asm__(".global FUN_080b03e0\n.set FUN_080b03e0, _ZN7CNvCapsD2Ev");
__asm__(".global FUN_080b04a0\n.set FUN_080b04a0, _ZN7CNvCapsD1Ev");
__asm__(".global FUN_080b0560\n.set FUN_080b0560, _ZN7CNvCapsD0Ev");

CNvCaps::CNvCaps() : m_a(0), m_b(0)
{
    m_a = 450;
}

CNvCaps::~CNvCaps()
{
}
