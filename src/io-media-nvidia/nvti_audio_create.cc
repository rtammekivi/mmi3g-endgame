/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN12CNvAudioNVTI2a0EPjP9NvtiOwneri=d_0837c950 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZnwjRKSt9nothrow_t=0x08045d08 _ZdlPvRKSt9nothrow_t=0x08045c9c _ZSt7nothrow=0x083806d0 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <map>
#include <new>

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
    void Start(int ms);
    void SetCallback(void (*cb)(void *), void *ctx);
    int d[11];
};
__asm__(".set _ZN8CNvTimerC1Eii, FUN_08165f20");
__asm__(".set _ZN8CNvTimerD1Ev, FUN_081661c0");
__asm__(".set _ZN8CNvTimer11SetCallbackEPFvPvES0_, FUN_081665a0");

struct CNvAutoLock {
    CNvAutoLock(CNvMutex *m);
    ~CNvAutoLock();
    void Unlock();
    int d[2];
};
__asm__(".set _ZN11CNvAutoLockC1EP8CNvMutex, FUN_08165640");
__asm__(".set _ZN11CNvAutoLockD1Ev, FUN_08165740");
__asm__(".set _ZN11CNvAutoLock6UnlockEv, FUN_081657c0");
__asm__(".set _ZN8CNvTimer4StopEv, FUN_08166900");
__asm__(".set _ZN8CNvTimer5StartEi, FUN_08166680");

struct NvtiOwner;

struct CAudio {
    CAudio();
    virtual ~CAudio();
    int Init(NvtiOwner *owner, int x4) __asm__("FUN_0817b0c0");
    int d[23];
    int Close() __asm__("FUN_0817b100");
};

struct INvAudio {
    virtual int a0(unsigned *out, NvtiOwner *owner, int x4) = 0;
    virtual int a1(unsigned h) = 0;
    virtual int a2() = 0;
    virtual int a3() = 0;
    virtual int a4(unsigned h) = 0;
    virtual int a5(unsigned h, int a, int b, int c, int d, int e) = 0;
    virtual int a6() = 0;
    virtual ~INvAudio() {}
};

struct CNvAudioNVTI : INvAudio {
    CNvAudioNVTI();
    int a0(unsigned *out, NvtiOwner *owner, int x4);
    int a1(unsigned h);
    int a2();
    int a3();
    int a4(unsigned h);
    int a5(unsigned h, int a, int b, int c, int d, int e);
    int a6();
    static void OnTimer(void *ctx);
    std::map<unsigned, void *> m_audio;
    CNvMutex m_mutex;
    CNvTimer m_timer;
};

__asm__(".set _ZN6CAudioC1Ev, FUN_0817b000");
__asm__(".set _ZNSt8_Rb_treeIjSt4pairIKjPvESt10_Select1stIS3_ESt4lessIjESaIS3_EE13insert_uniqueERKS3_, FUN_0817bbc0");
__asm__(".global FUN_0817a620\n.set FUN_0817a620, _ZN12CNvAudioNVTI2a0EPjP9NvtiOwneri");

template <class T> struct nv_ptr {
    T *p;
    explicit nv_ptr(T *x) : p(x) {}
    ~nv_ptr()
    {
        delete p;
        p = 0;
    }
    T *get() const { return p; }
    T *operator->() const { return p; }
    T *release()
    {
        T *t = p;
        p = 0;
        return t;
    }
};

int CNvAudioNVTI::a0(unsigned *out, NvtiOwner *owner, int x4)
{
    nv_ptr<CAudio> p(new (std::nothrow) CAudio);
    if (__builtin_expect(!p.get(), 0))
        return 0x80000010;
    int r = p->Init(owner, x4);
    bool failed = r < 0;
    if (failed)
        return r;
    unsigned h = (unsigned)p.release();
    CNvAutoLock l(&m_mutex);
    bool empty = m_audio.size() == 0;
    m_audio.insert(std::map<unsigned, void *>::value_type(h, (void *)x4));
    l.Unlock();
    if (empty)
        m_timer.Start(200);
    *out = h;
    return 0;
}
