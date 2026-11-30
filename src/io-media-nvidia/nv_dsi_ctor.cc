/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV4CDsi, 0x082c102c - 8");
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

struct CDsi : CBase {
    char pad8[28];
    NvHmsf eltm;
    char pad40[0x240 - 40];
    CDsi(sr_title *o);
};

CDsi::CDsi(sr_title *o) : CBase(o)
{
}

extern "C" void FUN_0826d500() __attribute__((alias("_ZN4CDsiC2EP8sr_title")));
extern "C" void FUN_0826d5c0() __attribute__((alias("_ZN4CDsiC1EP8sr_title")));
