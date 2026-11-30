/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV4CPci, 0x082c0fd4 - 8");
__asm__(".set _ZN6NvHmsfC1Ev, FUN_08112da0");
__asm__(".set _ZN4CHliC1EP8sr_title, FUN_0826c7a0");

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

struct CHli : CBase {
    char d[0x2d0 + 0x2fc - 0x2d0 + 20 - 8];
    CHli(sr_title *o);
};

struct CPci : CBase {
    char pad8[24];
    NvHmsf time;
    char pad36[36];
    CHli hli;
    CPci(sr_title *o);
};

CPci::CPci(sr_title *o) : CBase(o), hli(o)
{
}

extern "C" void FUN_0826c2c0() __attribute__((alias("_ZN4CPciC2EP8sr_title")));
extern "C" void FUN_0826c3a0() __attribute__((alias("_ZN4CPciC1EP8sr_title")));
