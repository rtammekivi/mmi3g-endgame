/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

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
    void set_bcd(unsigned v) __asm__("FUN_0828b260");
};

struct ap_hdr {
    unsigned cat;
    NvHmsf time;
    unsigned short prg;
    unsigned short cell;
    unsigned short still;
    void load(sr_stream *p) throw(int) __asm__("FUN_0826fb20");
};

struct ap_prg {
    unsigned cat;
    unsigned char x4;
    unsigned x8;
    unsigned x12;
    unsigned x16;
    unsigned char x20;
    void load(sr_stream *p) throw(int) __asm__("FUN_0826fc60");
};

struct ap_cell {
    unsigned char x0;
    unsigned char x1;
    unsigned x4;
    unsigned x8;
    void load(sr_stream *p) throw(int) __asm__("FUN_0826fdc0");
};

struct ap_still {
    unsigned char x0;
    unsigned char x1;
    unsigned short s;
    unsigned short e;
    void load(sr_stream *p) throw(int) __asm__("FUN_0826fee0");
};

void ap_hdr::load(sr_stream *const p) throw(int)
{
    cat = p->u32();
    time.set_bcd(p->u32());
    p->skip(2);
    prg = p->u16();
    cell = p->u16();
    still = p->u16();
}

void ap_prg::load(sr_stream *const p) throw(int)
{
    cat = p->u32();
    x4 = p->byte();
    p->skip(1);
    x8 = p->u32();
    x12 = p->u32();
    x16 = p->u32();
    x20 = p->byte();
    p->skip(1);
}

void ap_cell::load(sr_stream *const p) throw(int)
{
    x0 = p->byte();
    x1 = p->byte();
    p->skip(2);
    x4 = p->u32();
    x8 = p->u32();
}

void ap_still::load(sr_stream *const p) throw(int)
{
    x0 = p->byte();
    x1 = p->byte();
    s = p->u16();
    e = p->u16();
}
