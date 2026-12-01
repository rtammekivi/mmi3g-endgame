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

struct vt_vattr {
    unsigned short w;
    void load(sr_stream *p) throw(int) __asm__("FUN_0825fc80");
};

struct vt_aattr {
    unsigned short w0;
    unsigned short w1;
    unsigned char b4;
    unsigned char b5;
    void load(sr_stream *p) throw(int) __asm__("FUN_0825fd60");
};

struct vt_mc {
    unsigned char a;
    unsigned char b;
    unsigned char c;
};

struct vt_mcext {
    vt_mc e[8];
    void load(sr_stream *p) throw(int) __asm__("FUN_0825fea0");
};

void vt_vattr::load(sr_stream *const p) throw(int)
{
    w = p->u16();
}

void vt_aattr::load(sr_stream *const p) throw(int)
{
    w0 = p->u16();
    w1 = p->u16();
    p->skip(1);
    b4 = p->byte();
    p->skip(1);
    b5 = p->byte();
}

void vt_mcext::load(sr_stream *const p) throw(int)
{
    for (unsigned i = 0; i < 8; i++)
        e[i].a = p->byte();
    for (unsigned i = 0; i < 8; i++) {
        e[i].b = p->byte();
        e[i].c = p->byte();
    }
}
