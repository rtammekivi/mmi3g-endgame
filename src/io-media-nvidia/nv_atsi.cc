/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN5CAtsiD1Ev,_ZN5CAtsiD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV5CAtsi, 0x082c10e8 - 8");
__asm__(".set _ZTV9CAtsi_Mat, 0x082c30b4 - 8");
__asm__(".set _ZTV10CAts_Pgcit, 0x082c1114 - 8");
__asm__(".set _ZN9CAtsi_MatC1EP8sr_title, FUN_08290ea0");
__asm__(".set _ZN10CAts_PgcitC1EP8sr_title, FUN_0826ed40");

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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void *read(int a, unsigned off);
};

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct CAtsi_Mat : CBase {
    char d8[12];
    unsigned pgcit_sa;
    char d24[0x1b8 - 24];
    CAtsi_Mat(sr_title *o);
    void load(void *p) __asm__("FUN_08290ec0");
};

struct CAts_Pgcit : CBase {
    char d[0x14 - 8];
    CAts_Pgcit(sr_title *o);
    void load(void *p) __asm__("FUN_0826ef20");
};

struct CAtsi : CBase {
    CAtsi_Mat mat;
    CAts_Pgcit pgcit;
    CAtsi(sr_title *o);
    void load(int a) throw(int) __asm__("FUN_0826ebc0");
};

CAtsi::CAtsi(sr_title *o) : CBase(o), mat(o), pgcit(o)
{
}

void CAtsi::load(int a) throw(int)
{
    mat.load(title()->read(a, 0));
    pgcit.load(title()->read(a, mat.pgcit_sa));
}

extern "C" void FUN_0826e9c0() __attribute__((alias("_ZN5CAtsiC2EP8sr_title")));
extern "C" void FUN_0826eac0() __attribute__((alias("_ZN5CAtsiC1EP8sr_title")));
