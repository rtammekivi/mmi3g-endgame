/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN9CVts_AtrtD1Ev,_ZN9CVts_AtrtD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV9CVts_Atrt, 0x082c2ff4 - 8");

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

struct vt_mcext {
    unsigned char b[24];
    void load(sr_stream *p) throw(int) __asm__("FUN_0825fea0");
};

struct sr_ctx {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void set_info(int a, int b, int c, int d, int e, const char *s, int f);
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void menu_attrs(vt_vattr *v, unsigned char na, vt_aattr *a, unsigned char ns, ifo_field5 *s);
    virtual void vtsm_attrs(int n, vt_vattr *v, unsigned char na, vt_aattr *a, unsigned char ns, ifo_field5 *s);
    virtual void vts_attrs(int n, vt_vattr *v, unsigned char na, vt_aattr *a, vt_mcext *mc, unsigned char ns,
                           ifo_field5 *s);
};

struct sr_title {
    virtual void v0();
    virtual void v1();
    virtual sr_ctx *ctx();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void *nav();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int *get();
};

struct vt_disc {
    char d[116];
    unsigned menu_attrs;
};
vt_disc *vt_disc_of(int *t) __asm__("FUN_08205ac0");

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct CVts_Atrt : CBase {
    CVts_Atrt(sr_title *o);
    void load(sr_stream *p) throw(int) __asm__("FUN_082901e0");
};

CVts_Atrt::CVts_Atrt(sr_title *o) : CBase(o)
{
}

void CVts_Atrt::load(sr_stream *const p) throw(int)
{
    if (!vt_disc_of(title()->get())->menu_attrs)
        return;
    unsigned short n = p->u16();
    unsigned na, ns;
    p->skip(6);
    p->skip(n * 4);
    for (unsigned i = 0; i < n; i++) {
        vt_aattr a[8];
        vt_mcext mc[8];
        ifo_field5 s[32];
        vt_vattr v;
        p->skip(8);
        v.load(p);
        p->advance(12);
        na = p->read(4);
        a[0].load(p);
        p->skip(72);
        p->advance(10);
        ns = p->read(6);
        s[0].load(p);
        p->skip(0xa4);
        title()->ctx()->vtsm_attrs(i + 1, &v, na, a, ns, s);
        v.load(p);
        p->advance(12);
        na = p->read(4);
        for (unsigned j = 0; j < 8; j++)
            a[j].load(p);
        p->skip(16);
        p->advance(10);
        ns = p->read(6);
        for (unsigned j = 0; j < 32; j++)
            s[j].load(p);
        p->skip(2);
        for (unsigned j = 0; j < 8; j++)
            mc[j].load(p);
        p->skip(40);
        title()->ctx()->vts_attrs(i + 1, &v, na, a, mc, ns, s);
    }
}

extern "C" void FUN_082901c0() __attribute__((alias("_ZN9CVts_AtrtC1EP8sr_title")));
