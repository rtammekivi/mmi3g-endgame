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

struct pc_hli {
    void load(sr_stream *p) throw(int) __asm__("FUN_0826c800");
};

struct pc_info {
    void *vt;
    void *owner;
    unsigned nv_pck_lbn;
    unsigned short vobu_cat;
    unsigned uop_ctl;
    unsigned s_ptm;
    unsigned e_ptm;
    unsigned se_e_ptm;
    NvHmsf eltm;
    unsigned agl[9];
    pc_hli hli;

    void load(sr_stream *p) throw(int) __asm__("FUN_0826c480");
};

void pc_info::load(sr_stream *const p) throw(int)
{
    nv_pck_lbn = p->u32();
    vobu_cat = p->u16();
    p->skip(2);
    uop_ctl = p->u32();
    s_ptm = p->u32();
    e_ptm = p->u32();
    se_e_ptm = p->u32();
    eltm.set_bcd(p->u32());
    p->skip(32);
    for (unsigned i = 0; i < 9; i++)
        agl[i] = p->u32();
    hli.load(p);
}
