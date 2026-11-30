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
};

struct gi_ent {
    unsigned char count;
    unsigned char flags;
    unsigned short base;
    int x4;

    void load(sr_stream *p) throw(int) __asm__("FUN_081fe2c0");
};

void gi_ent::load(sr_stream *const p) throw(int)
{
    count = p->byte();
    flags = p->byte() & 3;
    base = p->u16();
    x4 = p->u32();
}
