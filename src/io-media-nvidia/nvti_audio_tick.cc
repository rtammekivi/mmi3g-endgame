/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <map>

struct CNvMutex {
    CNvMutex();
    ~CNvMutex();
    int d[2];
};
__asm__(".set _ZN8CNvMutexC1Ev, FUN_08165320");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");

struct CNvTimer {
    CNvTimer(int a, int b);
    ~CNvTimer();
    void Stop();
    void SetCallback(void (*cb)(void *), void *ctx);
    int d[11];
};
__asm__(".set _ZN8CNvTimerC1Eii, FUN_08165f20");
__asm__(".set _ZN8CNvTimerD1Ev, FUN_081661c0");
__asm__(".set _ZN8CNvTimer11SetCallbackEPFvPvES0_, FUN_081665a0");

struct CNvAutoLock {
    CNvAutoLock(CNvMutex *m);
    ~CNvAutoLock();
    int d[2];
};
__asm__(".set _ZN11CNvAutoLockC1EP8CNvMutex, FUN_08165640");
__asm__(".set _ZN11CNvAutoLockD1Ev, FUN_08165740");
__asm__(".set _ZN8CNvTimer4StopEv, FUN_08166900");

struct CAudio {
    virtual ~CAudio();
    int Close() __asm__("FUN_0817b100");
};

struct INvAudio {
    virtual int a0() = 0;
    virtual int a1(unsigned h) = 0;
    virtual int a2() = 0;
    virtual int a3() = 0;
    virtual int a4() = 0;
    virtual int a5() = 0;
    virtual int a6() = 0;
    virtual ~INvAudio() {}
};

struct CNvAudioNVTI : INvAudio {
    CNvAudioNVTI();
    int a0();
    int a1(unsigned h);
    int a2();
    int a3();
    int a4();
    int a5();
    int a6();
    static void OnTimer(void *ctx);
    void Tick();
    std::map<unsigned, void *> m_audio;
    CNvMutex m_mutex;
    CNvTimer m_timer;
};

__asm__(".set _ZNSt22_Rb_tree_base_iterator12_M_incrementEv, FUN_08103a00");
__asm__(".global FUN_0817b460\n.set FUN_0817b460, _ZN12CNvAudioNVTI4TickEv");

struct INvtiSink {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void Notify(long long t, long long x);
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual int Time(long long *t);
};

void CNvAudioNVTI::Tick()
{
    CNvAutoLock l(&m_mutex);
    for (std::map<unsigned, void *>::iterator it = m_audio.begin(); it != m_audio.end(); ++it) {
        INvtiSink *s = (INvtiSink *)it->second;
        if (s) {
            long long t;
            bool ok = s->Time(&t) >= 0;
            if (ok)
                s->Notify(t, 0);
        }
    }
}
