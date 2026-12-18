/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: memset=0x08045954 */
__asm__(".set _ZTV4CHli, 0x082c1000 - 8");

extern "C" void *memset(void *, int, unsigned) throw();

struct sr_title;

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct hl_gi {
    unsigned char d[24];
};

struct hl_btn {
    unsigned char d[20];
};

struct CHli : CBase {
    hl_gi gi;
    unsigned colit[3][2];
    hl_btn btn[36];
    unsigned valid;
    unsigned shown;
    CHli(sr_title *o);
    virtual void k();
};

CHli::CHli(sr_title *o) : CBase(o), valid(0), shown(0)
{
    memset(&gi, 0, sizeof gi);
    memset(colit, 0, sizeof colit);
    memset(btn, 0, sizeof btn);
}

extern "C" void FUN_0826c740() __attribute__((alias("_ZN4CHliC2EP8sr_title")));
extern "C" void FUN_0826c7a0() __attribute__((alias("_ZN4CHliC1EP8sr_title")));
