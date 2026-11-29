/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct au_lock {
    int d[2];
    au_lock(void *m);
    ~au_lock();
};
__asm__(".set _ZN7au_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7au_lockD1Ev, FUN_08165740");

extern const long long au_time_invalid __asm__("d_082a6a18");

struct au_sub {
    char pad[24];
    long long base;
    long long t;
};

struct au_event {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void signal();
};

struct au_base0 {
    virtual void b0();
    int x4;
    int x8;
};

struct au_clock : au_base0, au_event {
    char pad2[64];
    char lock[44];
    au_sub sub;
    void seek(long long t, long long preroll, long long now);
};

void au_clock::seek(long long t, long long preroll, long long now)
{
    if (t == au_time_invalid)
        return;
    au_lock l(lock);
    sub.t = now;
    sub.base = t - preroll;
    signal();
}

extern "C" void FUN_080b29a0(void) __attribute__((alias("_ZN8au_clock4seekExxx")));
