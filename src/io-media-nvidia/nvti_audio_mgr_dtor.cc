/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN12CNvAudioNVTID0Ev=FUN_0817b7a0 -lsda=FUN_0817b7a0=d_0837c918 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZdlPv=0x08045420 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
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
    void SetCallback(void (*cb)(void *), void *ctx);
    int d[11];
};
__asm__(".set _ZN8CNvTimerC1Eii, FUN_08165f20");
__asm__(".set _ZN8CNvTimerD1Ev, FUN_081661c0");
__asm__(".set _ZN8CNvTimer11SetCallbackEPFvPvES0_, FUN_081665a0");

struct INvAudio {
    virtual int a0() = 0;
    virtual int a1() = 0;
    virtual int a2() = 0;
    virtual int a3() = 0;
    virtual int a4() = 0;
    virtual int a5() = 0;
    virtual int a6() = 0;
    virtual ~INvAudio() {}
};

struct CNvAudioNVTI : INvAudio {
    CNvAudioNVTI() : m_timer(0, 0) {}
    int a0() { return 0; }
    int a1() { return 0; }
    int a2() { return 0; }
    int a3() { return 0; }
    int a4() { return 0; }
    int a5() { return 0; }
    int a6() { return 0; }
    static void OnTimer(void *ctx);
    std::map<unsigned, void *> m_audio;
    CNvMutex m_mutex;
    CNvTimer m_timer;
};

__asm__(".set _ZTV8INvAudio, 0x082b7790");
__asm__(".set _ZTV12CNvAudioNVTI, 0x082b76b8");
__asm__(".set _ZN12CNvAudioNVTI7OnTimerEPv, FUN_0817b5e0");
__asm__(".set _ZNSt8_Rb_treeIjSt4pairIKjPvESt10_Select1stIS3_ESt4lessIjESaIS3_EE8_M_eraseEPSt13_Rb_tree_nodeIS3_E, FUN_0817bb60");


template <class T> void nvti_new(void *p) { new (p) T(); }
template void nvti_new<CNvAudioNVTI>(void *p);
