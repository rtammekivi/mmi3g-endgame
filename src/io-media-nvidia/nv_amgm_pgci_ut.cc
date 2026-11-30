/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN13CAmgm_Pgci_UtD1Ev,_ZN13CAmgm_Pgci_UtD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV8CPgci_Ut, 0x082c0f90 - 8");
__asm__(".set _ZTV13CAmgm_Pgci_Ut, 0x082c1178 - 8");
__asm__(".set _ZN8CPgci_UtC2EP8sr_title, FUN_08269e80");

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
    virtual void *get();
};

struct sr_stream {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned short u16();
    virtual void v7();
    virtual void v8();
    virtual int read(int n);
    virtual void v10();
    virtual void v11();
    virtual void skip(int n);
    virtual void advance(int n);
    virtual void v14();
    virtual void seek(unsigned off, int whence);
};

struct vt_disc {
    char d[112];
    unsigned n112;
};
vt_disc *vt_disc_of(void *t) __asm__("FUN_08205ac0");
void am_set_flags(void *t, unsigned char f) __asm__("FUN_082066a0");

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct CPgci_Ut : CBase {
    unsigned short id;
    unsigned short x10;
    CPgci_Ut(sr_title *o);
    void load(sr_stream *p, unsigned n) throw(int) __asm__("FUN_08269ec0");
};

struct CAmgm_Pgci_Ut : CPgci_Ut {
    unsigned char flags;
    unsigned x16;
    CAmgm_Pgci_Ut(sr_title *o);
    void load(sr_stream *p) throw(int) __asm__("FUN_08270220");
    int flag(int type) __asm__("FUN_08270340");
};

CAmgm_Pgci_Ut::CAmgm_Pgci_Ut(sr_title *o) : CPgci_Ut(o)
{
}

void CAmgm_Pgci_Ut::load(sr_stream *p) throw(int)
{
    CPgci_Ut::load(p, vt_disc_of(title()->get())->n112);
    am_set_flags(title()->get(), flags);
}

int CAmgm_Pgci_Ut::flag(int type)
{
    switch (type) {
    case 2:
        return (flags >> 7) & 1;
    }
    return 0;
}

extern "C" void FUN_082701e0() __attribute__((alias("_ZN13CAmgm_Pgci_UtC2EP8sr_title")));
extern "C" void FUN_08270200() __attribute__((alias("_ZN13CAmgm_Pgci_UtC1EP8sr_title")));
