/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct au_lock {
    int d[2];
    au_lock(void *m);
    ~au_lock();
};
__asm__(".set _ZN7au_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7au_lockD1Ev, FUN_08165740");

struct au_sub {
    char pad[24];
    long long base;
    long long t;
    long long at(long long now, float rate)
    {
        return base + (long long)((double)(now - t) * rate);
    }
};

struct au_clock {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual long long now();
    char pad[76];
    char lock[44];
    au_sub sub;
    char pad2[52];
    float rate;
};

long long au_clock_time(au_clock *c) __asm__("FUN_080b26e0");
long long au_clock_time(au_clock *c)
{
    au_lock l(c->lock);
    long long t = c->now();
    au_sub *const q = &c->sub;
    long long r = q->base + (long long)((double)(t - q->t) * c->rate);
    return r;
}
