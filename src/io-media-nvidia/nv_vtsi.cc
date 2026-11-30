/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN5CVtsiD1Ev,_ZN5CVtsiD0Ev -lsda=_ZN5CVtsiC2EP8sr_title=d_0837f418,_ZN5CVtsiC1EP8sr_title=d_0837f426,FUN_08267ba0=d_0837f434,FUN_08267d20=d_0837f448,FUN_08267e20=d_0837f45c */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV8sr_owner, 0x082bb72c - 8");
__asm__(".set _ZTV5CVtsi, 0x082c0dd8 - 8");
__asm__(".set _ZTV5vt_m0, 0x082c0da8 - 8");
__asm__(".set _ZTV5vt_m1, 0x082c0e38 - 8");
__asm__(".set _ZTV5vt_m2, 0x082c0e6c - 8");
__asm__(".set _ZTV5vt_m3, 0x082c0d4c - 8");
__asm__(".set _ZTV5vt_m4, 0x082c0e04 - 8");
__asm__(".set _ZN5vt_m0C1EP8sr_title, FUN_082675a0");
__asm__(".set _ZN5vt_m1C1EP8sr_title, FUN_08268300");
__asm__(".set _ZN5vt_m2C1EP8sr_title, FUN_082686c0");
__asm__(".set _ZN5vt_m3C1EP8sr_title, FUN_08267200");
__asm__(".set _ZN5vt_m4C1EP8sr_title, FUN_08268040");

struct sr_title {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int *get();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void *read(int a, unsigned off);
};

struct vt_ptt {
    char d[4];
    unsigned short id;
};
vt_ptt *vt_ptt_of(int *t) __asm__("FUN_08205ac0");

struct sr_owner {
    sr_title *const owner;
    sr_owner(sr_title *o) : owner(o) {}
    virtual ~sr_owner() {}
    virtual sr_title *title();
    virtual void o3();
};

struct vt_m0 : sr_owner {
    char d8[4];
    unsigned x12;
    unsigned x16;
    unsigned x20;
    unsigned x24;
    unsigned x28;
    unsigned x32;
    char d36[0x1f8 - 36];
    vt_m0(sr_title *o);
    void load(void *p) __asm__("FUN_082675c0");
};

struct vt_m1 : sr_owner {
    char d[0x12c0 - 8];
    vt_m1(sr_title *o);
    void load(void *p) __asm__("FUN_08268320");
};

struct vt_m2 : sr_owner {
    char d[0x14 - 8];
    vt_m2(sr_title *o);
    void reset() __asm__("FUN_082686e0");
};

struct vt_m3 : sr_owner {
    unsigned short id;
    char d[0x14 - 10];
    vt_m3(sr_title *o);
    void load(void *p) __asm__("FUN_08267220");
};

struct vt_m4 : sr_owner {
    char d[0x14 - 8];
    vt_m4(sr_title *o);
    void reset() __asm__("FUN_08268060");
    void load(void *p, int b) __asm__("FUN_08268080");
};

struct CVtsi : sr_owner {
    vt_m0 m0;
    vt_m1 m1;
    vt_m2 m2;
    vt_m3 m3;
    vt_m4 m4;
    CVtsi(sr_title *o);
    void load(int a) throw(int) __asm__("FUN_08267ba0");
    void load_tmap(int a, int b) throw(int) __asm__("FUN_08267d20");
    void load_ptt(int a) throw(int) __asm__("FUN_08267e20");
    unsigned f24() __asm__("FUN_08267f60");
    unsigned f20() __asm__("FUN_08267f80");
};

CVtsi::CVtsi(sr_title *o) : sr_owner(o), m0(o), m1(o), m2(o), m3(o), m4(o)
{
}

void CVtsi::load(int a) throw(int)
{
    m0.load(title()->read(a, 0));
    m1.load(title()->read(a, m0.x20));
    m2.reset();
    if (m0.x28)
        m3.load(title()->read(a, m0.x28));
    m4.reset();
}

void CVtsi::load_tmap(int a, int b) throw(int)
{
    if (m0.x32)
        m4.load(title()->read(a, m0.x32), b);
}

void CVtsi::load_ptt(int a) throw(int)
{
    if (m0.x28) {
        vt_m3 *t = &m3;
        int id = t->id;
        if (id != vt_ptt_of(title()->get())->id)
            t->load(title()->read(a, m0.x28));
    }
}

unsigned CVtsi::f24()
{
    return m0.x16;
}

unsigned CVtsi::f20()
{
    return m0.x12;
}
