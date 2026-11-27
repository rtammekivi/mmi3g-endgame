/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZTV5FqEvB, d_082b8984");
__asm__(".set _ZTV7FqEvOwn, d_082b9548");
__asm__(".set _ZN4FqEvC1Ev, FUN_0819ab40");
__asm__(".set _ZN4FqEvD1Ev, FUN_0819b1a0");

struct FqEvB {
    virtual void m0();
    virtual ~FqEvB() {}
};

struct FqEv {
    int x[6];
    FqEv();
    ~FqEv();
};

int fq_ev_owner_get(void) __asm__("FUN_080c6f60");

struct FqEvOwn : FqEvB {
    FqEv ev;
    int owner;
    int x20;
    void m0();
    FqEvOwn();
};

FqEvOwn::FqEvOwn()
{
    owner = fq_ev_owner_get();
    x20 = 0;
}
extern "C" void FUN_08198c60(void)
    __attribute__((alias("_ZN7FqEvOwnC2Ev")));
extern "C" void FUN_08198d60(void)
    __attribute__((alias("_ZN7FqEvOwnC1Ev")));

int fq_ev_init(char *p, int a, int b, int c) __asm__("FUN_0819b8e0");

int fq_ev_init_thunk(char *p, int a, int b, int c) __asm__("FUN_08198e60");
int fq_ev_init_thunk(char *p, int a, int b, int c)
{
    return fq_ev_init(p + 4, a, b, c);
}
