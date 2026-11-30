/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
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
    virtual unsigned bits(int n);
    virtual void v10();
    virtual void v11();
    virtual void skip(unsigned n);
};

struct hl_cmd {
    unsigned w[2];
    void load(sr_stream *p) __asm__("FUN_082620c0");
};

struct hl_btn {
    unsigned pos0;
    unsigned pos1;
    unsigned nb;
    hl_cmd cmd;
};

struct hl_info {
    void *vt;
    void *owner;
    unsigned short status;
    unsigned s_ptm;
    unsigned e_ptm;
    unsigned btn_e_ptm;
    unsigned short grp;
    unsigned char ofs;
    unsigned char nbtn;
    unsigned char nsl;
    unsigned char fosl_btn;
    unsigned char fac;
    unsigned colit[3][2];
    hl_btn btn[36];

    void load(sr_stream *p) throw(int) __asm__("FUN_0826c800");
};

void hl_info::load(sr_stream *const p) throw(int)
{
    status = p->u16();
    s_ptm = p->u32();
    e_ptm = p->u32();
    btn_e_ptm = p->u32();
    grp = p->u16();
    ofs = p->byte();
    nbtn = p->byte();
    nsl = p->byte();
    p->skip(1);
    fosl_btn = p->byte();
    fac = p->byte();
    for (unsigned i = 0; i < 3; i++) {
        colit[i][0] = p->u32();
        colit[i][1] = p->u32();
    }
    for (unsigned i = 0; i < 36; i++) {
        btn[i].pos0 = p->bits(24);
        btn[i].pos1 = p->bits(24);
        btn[i].nb = p->u32();
        btn[i].cmd.load(p);
    }
}
