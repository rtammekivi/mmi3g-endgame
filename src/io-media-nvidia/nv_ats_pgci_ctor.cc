/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV9CAts_Pgci, 0x082c1148 - 8");
__asm__(".set _ZN6NvHmsfC1Ev, FUN_08112da0");

struct sr_title;

struct NvHmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    NvHmsf();
};

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct CAts_Pgci : CBase {
    char pad8[4];
    NvHmsf eltm;
    char pad16[0x200];
    CAts_Pgci(sr_title *o);
};

CAts_Pgci::CAts_Pgci(sr_title *o) : CBase(o)
{
}

extern "C" void FUN_0826f120() __attribute__((alias("_ZN9CAts_PgciC2EP8sr_title")));
extern "C" void FUN_0826f1e0() __attribute__((alias("_ZN9CAts_PgciC1EP8sr_title")));
