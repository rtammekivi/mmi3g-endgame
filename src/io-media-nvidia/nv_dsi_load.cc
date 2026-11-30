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

struct NvHmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    void set_bcd(unsigned v) __asm__("FUN_0828b260");
};

struct ds_agl {
    unsigned dsta;
    unsigned short sz;
};

struct ds_pbi {
    unsigned a;
    unsigned b;
};

struct ds_info {
    void *vt;
    void *owner;
    unsigned scr;
    unsigned pck_scr;
    unsigned pck_lbn;
    unsigned vobu_ea;
    unsigned ref1_ea;
    unsigned ref2_ea;
    unsigned short vobu_vob;
    unsigned char vobu_c;
    unsigned char vobu_cell;
    NvHmsf eltm;
    unsigned short cat;
    unsigned ilvu_ea;
    unsigned ilvu_end;
    unsigned short ilvu_sz;
    unsigned ilvu_sa;
    unsigned nxt_ilvu_sa;
    ds_pbi sml_vob[8];
    ds_pbi sml_aud[8];
    ds_agl agl[9];
    unsigned sri[42];
    unsigned short synca[8];
    unsigned syncsp[32];

    void load(sr_stream *p) throw(int) __asm__("FUN_0826d680");
};

void ds_info::load(sr_stream *const p) throw(int)
{
    scr = p->u32();
    pck_scr = p->u32();
    pck_lbn = p->u32();
    vobu_ea = p->u32();
    ref1_ea = p->u32();
    ref2_ea = p->u32();
    vobu_vob = p->u16();
    vobu_c = p->byte();
    vobu_cell = p->byte();
    eltm.set_bcd(p->u32());
    cat = p->u16();
    ilvu_ea = p->u32();
    ilvu_end = p->u32();
    ilvu_sz = p->u16();
    ilvu_sa = p->u32();
    nxt_ilvu_sa = p->u32();
    for (unsigned i = 0; i < 8; i++) {
        sml_vob[i].a = p->u32();
        sml_vob[i].b = p->u32();
    }
    for (unsigned i = 0; i < 8; i++) {
        sml_aud[i].a = p->u32();
        sml_aud[i].b = p->u32();
    }
    for (unsigned i = 0; i < 9; i++) {
        agl[i].dsta = p->u32();
        agl[i].sz = p->u16();
    }
    for (unsigned i = 0; i < 42; i++)
        sri[i] = p->u32();
    for (unsigned i = 0; i < 8; i++)
        synca[i] = p->u16();
    for (unsigned i = 0; i < 32; i++)
        syncsp[i] = p->u32();
}
