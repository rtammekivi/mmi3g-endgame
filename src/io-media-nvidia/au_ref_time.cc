/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct au_lock {
    int d[2];
    au_lock(void *m);
    ~au_lock();
};
__asm__(".set _ZN7au_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7au_lockD1Ev, FUN_08165740");

struct INvClock {
    virtual void v0();
    virtual void v1();
    virtual long long Time();
};

struct au_ref {
    char pad[88];
    char mutex[84];
    INvClock *clk;
    long long Time();
};

long long au_ref::Time()
{
    au_lock l(mutex);
    return clk->Time();
}
__asm__(".global FUN_080b2600\n.set FUN_080b2600, _ZN6au_ref4TimeEv");
