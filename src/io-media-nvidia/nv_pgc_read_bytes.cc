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

struct pr_bytes {
    unsigned char b[1];
    void load(sr_stream *p, unsigned n) throw(int) __asm__("FUN_0826be00");
};

void pr_bytes::load(sr_stream *p, unsigned n) throw(int)
{
    for (unsigned i = 0; i < n; i++)
        b[i] = p->byte();
}
