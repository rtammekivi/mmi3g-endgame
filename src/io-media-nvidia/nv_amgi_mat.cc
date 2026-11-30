/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN9CAmgi_MatD1Ev,_ZN9CAmgi_MatD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV9CAmgi_Mat, 0x082c30f4 - 8");

struct sr_stream {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void bytes(char *d, int n);
    virtual void check(const char *id, int n);
    virtual unsigned u32();
    virtual unsigned short u16();
    virtual unsigned char byte();
    virtual void v8();
    virtual int read(int n);
    virtual void v10();
    virtual void v11();
    virtual void skip(int n);
    virtual void advance(int n);
};

extern const char amgi_mat_id[] __asm__("d_082c30dc");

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

struct ifo_field5 {
    unsigned short a;
    unsigned short b;
    unsigned char c;
    void load(sr_stream *p) throw(int) __asm__("FUN_08260320");
};

struct sr_ctx {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void set_info(int a, int b, int c, int d, int e, const char *s, int f);
};

struct sr_title {
    virtual void v0();
    virtual void v1();
    virtual sr_ctx *ctx();
};

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct CAmgi_Mat : CBase {
    unsigned x8;
    unsigned x12;
    unsigned x16;
    unsigned x20;
    unsigned x24;
    vt_vattr menu_v;
    unsigned menu_ns;
    ifo_field5 menu_s;
    unsigned menu_na;
    vt_aattr menu_a;
    CAmgi_Mat(sr_title *o);
    void load(sr_stream *p) throw(int) __asm__("FUN_08291100");
};

CAmgi_Mat::CAmgi_Mat(sr_title *o) : CBase(o)
{
}

void CAmgi_Mat::load(sr_stream *const p) throw(int)
{
    p->check(amgi_mat_id, 12);
    p->skip(26);
    unsigned short a = p->u16();
    unsigned short b = p->u16();
    p->advance(6);
    int c = p->read(2);
    p->skip(3);
    p->skip(18);
    char name[33];
    p->bytes(name, 32);
    name[32] = 0;
    p->skip(96);
    title()->ctx()->set_info(0, a, b, c, 0, name, 0);
    x8 = p->u32();
    x12 = p->u32();
    x16 = p->u32();
    x20 = p->u32();
    p->skip(4);
    x24 = p->u32();
    p->skip(40);
    menu_v.load(p);
    p->skip(82);
    menu_ns = p->u16() & 63;
    menu_s.load(p);
    menu_na = p->u16() & 15;
    menu_a.load(p);
}

extern "C" void FUN_082910e0() __attribute__((alias("_ZN9CAmgi_MatC1EP8sr_title")));
