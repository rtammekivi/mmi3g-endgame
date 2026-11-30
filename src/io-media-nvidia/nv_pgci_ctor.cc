/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV5CPgci, 0x082c0fa8 - 8");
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

struct CPgci_Cell {
    unsigned cat;
    NvHmsf time;
    unsigned first;
    unsigned ilvu_end;
    unsigned last_vobu;
    unsigned last;
};

struct CPgci : CBase {
    unsigned id;
    CPgci_Cell cells[255];
    unsigned hdr;
    NvHmsf time;
    CPgci(sr_title *o);
};

CPgci::CPgci(sr_title *o) : CBase(o)
{
}

extern "C" void FUN_0826a5e0() __attribute__((alias("_ZN5CPgciC2EP8sr_title")));
extern "C" void FUN_0826a6c0() __attribute__((alias("_ZN5CPgciC1EP8sr_title")));
