/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN13CVtsm_Pgci_UtD1Ev,_ZN13CVtsm_Pgci_UtD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV8CPgci_Ut, 0x082c0f90 - 8");
__asm__(".set _ZTV13CVtsm_Pgci_Ut, 0x082c0d4c - 8");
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
void vt_set_ptt_flags(void *t, unsigned char f) __asm__("FUN_082066e0");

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

struct CVtsm_Pgci_Ut : CPgci_Ut {
    unsigned char flags;
    unsigned x16;
    CVtsm_Pgci_Ut(sr_title *o);
    void load(sr_stream *p) throw(int) __asm__("FUN_08267220");
    int flag(int type) __asm__("FUN_08267480");
};

CVtsm_Pgci_Ut::CVtsm_Pgci_Ut(sr_title *o) : CPgci_Ut(o)
{
}

void CVtsm_Pgci_Ut::load(sr_stream *p) throw(int)
{
    CPgci_Ut::load(p, vt_disc_of(title()->get())->n112);
    p->seek(x16, 0);
    unsigned n = p->u16();
    p->skip(6);
    for (unsigned i = 0; i < n; i++) {
        p->advance(4);
        int t = p->read(4);
        p->advance(56);
        switch (t) {
        case 3:
            flags |= 0x80;
            break;
        case 4:
            flags |= 0x40;
            break;
        case 5:
            flags |= 0x20;
            break;
        case 6:
            flags |= 0x10;
            break;
        case 7:
            flags |= 0x08;
            break;
        }
    }
    vt_set_ptt_flags(title()->get(), flags);
}

int CVtsm_Pgci_Ut::flag(int type)
{
    switch (type) {
    case 3:
        return (flags >> 7) & 1;
    case 4:
        return (flags >> 6) & 1;
    case 5:
        return (flags >> 5) & 1;
    case 6:
        return (flags >> 4) & 1;
    case 7:
        return (flags >> 3) & 1;
    }
    return 0;
}

extern "C" void FUN_08267200() __attribute__((alias("_ZN13CVtsm_Pgci_UtC1EP8sr_title")));
