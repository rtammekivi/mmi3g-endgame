/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZN6NvHmsfC1Ev, FUN_08112da0");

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
};

struct NvHmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    NvHmsf();
    void set_bcd(unsigned v) __asm__("FUN_0828b260");
};

struct se_vattr {
    unsigned short w[3];
    void load(sr_stream *p) __asm__("FUN_08260020");
};

struct se_aattr {
    unsigned short w[9];
    void load(sr_stream *p) __asm__("FUN_08260220");
};

struct CSappt_Elem {
    unsigned char a;
    unsigned char b;
    unsigned x4;
    NvHmsf t0;
    NvHmsf t1;
    se_vattr v;
    se_aattr au;
    unsigned x40;
    unsigned x44;
    unsigned x48;
    unsigned char x52;
    CSappt_Elem();
    void load(sr_stream *p) throw(int) __asm__("FUN_0826e260");
};

CSappt_Elem::CSappt_Elem()
{
}

void CSappt_Elem::load(sr_stream *const p) throw(int)
{
    a = p->byte();
    b = p->byte();
    x4 = p->u32();
    t0.set_bcd(p->u32());
    t1.set_bcd(p->u32());
    v.load(p);
    au.load(p);
    x40 = p->u32();
    x44 = p->u32();
    x48 = p->u32();
    x52 = p->byte();
    p->skip(1);
}

extern "C" void FUN_0826e1e0() __attribute__((alias("_ZN11CSappt_ElemC2Ev")));
extern "C" void FUN_0826e220() __attribute__((alias("_ZN11CSappt_ElemC1Ev")));
