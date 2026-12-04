/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN6CStateD1Ev=FUN_081fd520 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 */
__asm__(".set _ZTV7sr_base, 0x082bb68c - 8");
__asm__(".set _ZTV8sr_owner, 0x082bb72c - 8");
__asm__(".set _ZTV5CSprm, 0x082c0ab4 - 8");
__asm__(".set _ZTV6CState, 0x082bb654");
__asm__(".set _ZN8sr_mutexD1Ev, FUN_08165400");
__asm__(".set _ZN8sr_timerD1Ev, FUN_081661c0");
__asm__(".set _ZN5CGprmD1Ev, FUN_081fd260");

struct sr_title;

struct sr_mutex {
    int d[2];
    ~sr_mutex();
};

struct sr_timer {
    char d[48];
    ~sr_timer();
};

struct sr_owner {
    sr_title *const owner;
    sr_owner(sr_title *o) : owner(o) {}
    virtual ~sr_owner() {}
    virtual sr_title *title();
    virtual void o3();
};

struct sr_base {
    virtual ~sr_base() {}
    virtual void s2();
    virtual void s3(int v) = 0;
};

struct CSprm : sr_base, sr_owner {
    unsigned short sprm[26];
    sr_timer timer;
    sr_mutex mtx;
    CSprm(sr_title *o);
    virtual void s4(int v);
    void s2();
    void s3(int v);
};

struct CGprm {
    char d[0x98];
    ~CGprm();
};

struct CState : sr_owner {
    char pad8[0x8c - 8];
    CSprm sprm;
    CGprm gprm;
    CState(sr_title *o);
    sr_title *title() { return 0; }
    void o3() {}
};

extern char cs_vt[] __asm__("_ZTV6CState");
template <int N> void *cs_ref() { return cs_vt; }
template void *cs_ref<0>();
