/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN5CAmgiD1Ev,_ZN5CAmgiD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV5CAmgi, 0x082c11ac - 8");
__asm__(".set _ZN9CAmgi_MatC1EP8sr_title, FUN_082910e0");
__asm__(".set _ZN9CAtt_SrptC1EP8sr_title, FUN_0826e420");
__asm__(".set _ZN10CAott_SrptC1EP8sr_title, FUN_0826e720");
__asm__(".set _ZN13CAmgm_Pgci_UtC1EP8sr_title, FUN_08270200");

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

struct CAmgi_Mat : CBase {
    unsigned x8;
    unsigned att_srpt;
    unsigned aott_srpt;
    unsigned pgci_ut;
    char d24[56 - 24];
    CAmgi_Mat(sr_title *o);
    void load(void *p) __asm__("FUN_08291100");
};

struct CAtt_Srpt : CBase {
    char d[0x63c - 8];
    CAtt_Srpt(sr_title *o);
    void load(void *p) __asm__("FUN_0826e440");
};

struct CAott_Srpt : CBase {
    char d[0x63c - 8];
    CAott_Srpt(sr_title *o);
    void load(void *p) __asm__("FUN_0826e740");
};

struct CAmgm_Pgci_Ut : CBase {
    char d[0x14 - 8];
    CAmgm_Pgci_Ut(sr_title *o);
    void load(void *p) __asm__("FUN_08270220");
};

struct CAmgi : CBase {
    CAmgi_Mat mat;
    CAtt_Srpt att;
    CAott_Srpt aott;
    CAmgm_Pgci_Ut ut;
    CAmgi(sr_title *o);
    void load(int a) throw(int) __asm__("FUN_08270640");
};

CAmgi::CAmgi(sr_title *o) : CBase(o), mat(o), att(o), aott(o), ut(o)
{
}

void CAmgi::load(int a) throw(int)
{
    mat.load(title()->read(a, 0));
    att.load(title()->read(a, mat.att_srpt));
    aott.load(title()->read(a, mat.aott_srpt));
    if (mat.pgci_ut)
        ut.load(title()->read(a, mat.pgci_ut));
}

extern "C" void FUN_082703c0() __attribute__((alias("_ZN5CAmgiC2EP8sr_title")));
extern "C" void FUN_08270500() __attribute__((alias("_ZN5CAmgiC1EP8sr_title")));
