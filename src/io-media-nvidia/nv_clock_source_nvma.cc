/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad */
/* asmtree-syms: __floatdidf=0x08045030 __fixunsdfdi=0x08045a98 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct INvAvSync {
    struct IReferenceClock {
        virtual ~IReferenceClock() {}
        virtual long long GetTime() = 0;
    };
};

struct au_lock {
    int d[2];
    au_lock(void *m);
    ~au_lock();
};
__asm__(".set _ZN7au_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7au_lockD1Ev, FUN_08165740");

long long nvma_src_time(void *src) __asm__("FUN_08151f80");

struct CNvMutex {
    CNvMutex();
    ~CNvMutex();
    int m[4];
};

struct CNvClockSourceNVMA : INvAvSync::IReferenceClock {
    CNvClockSourceNVMA(void *src);
    virtual long long GetTime();
    virtual ~CNvClockSourceNVMA();
    void *m_src;
    CNvMutex m_mutex;
};

__asm__(".set _ZTVN9INvAvSync15IReferenceClockE, 0x082a5d7c - 8");
__asm__(".set _ZTV18CNvClockSourceNVMA, 0x082a4b20 - 8");
__asm__(".set _ZN8CNvMutexC1Ev, FUN_08165320");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".global FUN_080a0560\n.set FUN_080a0560, _ZN18CNvClockSourceNVMAC2EPv");
__asm__(".global FUN_080a0620\n.set FUN_080a0620, _ZN18CNvClockSourceNVMAC1EPv");
__asm__(".global FUN_080a06e0\n.set FUN_080a06e0, _ZN18CNvClockSourceNVMAD2Ev");
__asm__(".global FUN_080a07a0\n.set FUN_080a07a0, _ZN18CNvClockSourceNVMAD1Ev");
__asm__(".global FUN_080a0860\n.set FUN_080a0860, _ZN18CNvClockSourceNVMAD0Ev");

CNvClockSourceNVMA::CNvClockSourceNVMA(void *src) : m_src(src)
{
}

CNvClockSourceNVMA::~CNvClockSourceNVMA()
{
}

long long CNvClockSourceNVMA::GetTime()
{
    au_lock l(&m_mutex);
    long long t = nvma_src_time(m_src);
    return (unsigned long long)((double)(unsigned long long)t * 9e-05 + 0.5);
}
__asm__(".global FUN_080a0920\n.set FUN_080a0920, _ZN18CNvClockSourceNVMA7GetTimeEv");
