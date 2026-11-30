/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN9CVtsi_MatD1Ev,_ZN9CVtsi_MatD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV9CVtsi_Mat, 0x082c0da8 - 8");

struct sr_title;

struct sr_stream {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void check(const char *id, int n);
    virtual unsigned u32();
    virtual unsigned short u16();
    virtual void v7();
    virtual void v8();
    virtual int read(int n);
    virtual void v10();
    virtual void v11();
    virtual void skip(int n);
};

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct vt_vattr {
    unsigned short w;
    void load(sr_stream *p) __asm__("FUN_0825fc80");
};

struct vt_aattr {
    unsigned short w[3];
    void load(sr_stream *p) __asm__("FUN_0825fd60");
};

struct vt_sattr {
    unsigned short w[3];
    void load(sr_stream *p) __asm__("FUN_08260320");
};

struct vt_mcext {
    unsigned char b[24];
    void load(sr_stream *p) __asm__("FUN_0825fea0");
};

extern const char vt_vts_id[] __asm__("d_082c0d90");

struct CVtsi_Mat : CBase {
    unsigned cat;
    unsigned x12;
    unsigned x16;
    unsigned x20;
    unsigned x24;
    unsigned x28;
    unsigned x32;
    vt_vattr menu_v;
    unsigned menu_na;
    vt_aattr menu_a;
    unsigned menu_ns;
    vt_sattr menu_s;
    vt_vattr v;
    unsigned na;
    vt_aattr a[8];
    unsigned ns;
    vt_sattr s[32];
    vt_mcext mc[8];
    CVtsi_Mat(sr_title *o);
    void load(sr_stream *p) throw(int) __asm__("FUN_082675c0");
    unsigned category() __asm__("FUN_082678c0");
};

CVtsi_Mat::CVtsi_Mat(sr_title *o) : CBase(o)
{
}

void CVtsi_Mat::load(sr_stream *p) throw(int)
{
    p->check(vt_vts_id, 12);
    p->skip(22);
    cat = p->u32();
    p->skip(0x9a);
    x12 = p->u32();
    x16 = p->u32();
    x20 = p->u32();
    x24 = p->u32();
    x28 = p->u32();
    x32 = p->u32();
    p->skip(40);
    menu_v.load(p);
    menu_na = p->u16() & 15;
    menu_a.load(p);
    p->skip(72);
    menu_ns = p->u16() & 63;
    menu_s.load(p);
    p->skip(0xa4);
    v.load(p);
    na = p->u16() & 15;
    for (unsigned i = 0; i < 8; i++)
        a[i].load(p);
    p->skip(16);
    ns = p->u16() & 63;
    for (unsigned i = 0; i < 32; i++)
        s[i].load(p);
    p->skip(2);
    for (unsigned i = 0; i < 8; i++)
        mc[i].load(p);
}

unsigned CVtsi_Mat::category()
{
    return cat & 15;
}

extern "C" void FUN_082675a0() __attribute__((alias("_ZN9CVtsi_MatC1EP8sr_title")));
