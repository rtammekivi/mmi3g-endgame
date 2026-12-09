/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN8CPgci_UtD1Ev,_ZN8CPgci_UtD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV8CPgci_Ut, 0x082c0f90 - 8");

struct sr_ctx {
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
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void lu_count(unsigned n);
    virtual void lu(unsigned i, unsigned lang);
};

struct sr_title {
    virtual void v0();
    virtual void v1();
    virtual sr_ctx *ctx();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int *get();
};

struct sr_stream {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned u32();
    virtual unsigned short u16();
    virtual unsigned char byte();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void skip(int n);
    virtual void v13();
    virtual void v14();
    virtual void seek(long long off);
};

struct vt_disc {
    char d[4];
    unsigned short lang;
};
vt_disc *vt_disc_of(int *t) __asm__("FUN_08205ac0");

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct CPgci_Ut : CBase {
    unsigned short id;
    unsigned short lang;
    unsigned char flags;
    unsigned start;
    CPgci_Ut(sr_title *o);
    int pgc_offset(sr_stream *p, unsigned i, unsigned mask, unsigned *off) throw(int) __asm__("FUN_0826a380");
};

CPgci_Ut::CPgci_Ut(sr_title *o) : CBase(o), id(0xffff)
{
}

int CPgci_Ut::pgc_offset(sr_stream *p, unsigned i, unsigned mask, unsigned *off) throw(int)
{
    p->seek(start);
    unsigned n = p->u16();
    if (__builtin_expect(i == 0 || i > n, 0))
        return 0x80000048;
    p->seek(start + i * 8);
    if (__builtin_expect(mask == 0xffff, 0)) {
        p->skip(4);
        *off = start + p->u32();
        return 0;
    }
    unsigned cat = p->u32();
    unsigned o = p->u32();
    if (((cat >> 20) & 3) == 1) {
        for (;;) {
            if (cat & mask & 0xffff)
                break;
            cat = p->u32();
            o = p->u32();
            if (((cat >> 20) & 3) != 1)
                return 0x80000043;
            if (((cat >> 22) & 3) == 3)
                return 0x8000002d;
        }
    } else if (!(cat & mask & 0xffff))
        return 0x8000002d;
    register int d __asm__("r9");
    __asm__ ("" : "=r" (d));
    unsigned s = start + o;
    __asm__ ("" : "+r" (off) : "r" (d));
    *off = s;
    return 0;
}

