/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -lsda=FUN_08260020=d_0837f0e0,FUN_08260120=d_0837f0f4,FUN_08260220=d_0837f108,FUN_08260320=d_0837f11c,FUN_08260440=d_0837f130 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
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
    virtual unsigned char bits(int n);
    virtual void v10();
    virtual void v11();
    virtual void skip(int n);
};

struct ifo_bytes6 {
    unsigned char d[6];
    void load(sr_stream *p) throw(int) __asm__("FUN_08260020");
};

struct ifo_bytes16 {
    unsigned char d[16];
    void load(sr_stream *p) throw(int) __asm__("FUN_08260120");
};

struct ifo_bytes18 {
    unsigned char d[18];
    void load(sr_stream *p) throw(int) __asm__("FUN_08260220");
};

struct ifo_field5 {
    unsigned short a;
    unsigned short b;
    unsigned char c;
    void load(sr_stream *p) throw(int) __asm__("FUN_08260320");
};

struct ifo_field2 {
    unsigned short a;
    void load(sr_stream *p) throw(int) __asm__("FUN_08260440");
};

void ifo_bytes6::load(sr_stream *p) throw(int)
{
    for (unsigned i = 0; i < 6; i++)
        d[i] = p->byte();
}

void ifo_bytes16::load(sr_stream *p) throw(int)
{
    for (unsigned i = 0; i < 16; i++)
        d[i] = p->byte();
}

void ifo_bytes18::load(sr_stream *p) throw(int)
{
    for (unsigned i = 0; i < 18; i++)
        d[i] = p->byte();
}

void ifo_field5::load(sr_stream *p) throw(int)
{
    a = p->u16();
    b = p->u16();
    p->skip(1);
    c = p->byte();
}

void ifo_field2::load(sr_stream *p) throw(int)
{
    a = p->u16();
}
