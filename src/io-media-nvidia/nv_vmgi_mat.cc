/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN9CVmgi_MatD1Ev,_ZN9CVmgi_MatD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 __cxa_allocate_exception=0x08045c00 __cxa_throw=0x080458e8 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV9CVmgi_Mat, 0x082c3034 - 8");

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
int vt_region_check(int *t, unsigned char mask) __asm__("FUN_08205f20");
int vt_nav_flag(void *nav) __asm__("FUN_08204480");

struct hc_Crc;
hc_Crc *vt_crc_of(void *nav) __asm__("FUN_081fede0");
void hc_crc_update(hc_Crc *c, const void *p, int n) __asm__("FUN_0824b920");

extern const char vmgi_mat_id[] __asm__("d_082c301c");

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct CVmgi_Mat : CBase {
    unsigned x8;
    unsigned x12;
    unsigned tt_srpt;
    unsigned pgci_ut;
    unsigned ptl_mait;
    unsigned vts_atrt;
    unsigned txtdt_mg;
    vt_vattr menu_v;
    unsigned menu_na;
    vt_aattr menu_a;
    unsigned menu_ns;
    ifo_field5 menu_s;
    CVmgi_Mat(sr_title *o);
    void load(sr_stream *p) throw(int) __asm__("FUN_08290720");
};

CVmgi_Mat::CVmgi_Mat(sr_title *o) : CBase(o)
{
}

void CVmgi_Mat::load(sr_stream *const p) throw(int)
{
    int err;
    hc_Crc *crc = vt_crc_of(title()->nav());
    p->check(vmgi_mat_id, 12);
    unsigned last = p->u32();
    hc_crc_update(crc, &last, 4);
    p->skip(18);
    p->skip(1);
    unsigned char region = p->byte();
    p->skip(2);
    err = vt_region_check(title()->get(), region);
    if (err)
        throw err;
    unsigned short a = p->u16();
    unsigned short b = p->u16();
    p->advance(6);
    int c = p->read(2);
    p->skip(3);
    p->skip(18);
    char name[33];
    p->bytes(name, 32);
    name[32] = 0;
    p->skip(36);
    x8 = p->u32();
    hc_crc_update(crc, &x8, 4);
    title()->ctx()->set_info(region, a, b, c, x8 != 0, name, vt_nav_flag(title()->nav()));
    p->skip(56);
    x12 = p->u32();
    hc_crc_update(crc, &x12, 4);
    tt_srpt = p->u32();
    hc_crc_update(crc, &tt_srpt, 4);
    pgci_ut = p->u32();
    hc_crc_update(crc, &pgci_ut, 4);
    ptl_mait = p->u32();
    hc_crc_update(crc, &ptl_mait, 4);
    vts_atrt = p->u32();
    hc_crc_update(crc, &vts_atrt, 4);
    txtdt_mg = p->u32();
    hc_crc_update(crc, &txtdt_mg, 4);
    last = p->u32();
    hc_crc_update(crc, &last, 4);
    last = p->u32();
    hc_crc_update(crc, &last, 4);
    p->skip(32);
    menu_v.load(p);
    menu_na = p->u16() & 15;
    menu_a.load(p);
    p->skip(72);
    menu_ns = p->u16() & 63;
    menu_s.load(p);
    if (vt_disc_of(title()->get())->menu_attrs)
        title()->ctx()->menu_attrs(&menu_v, menu_na, &menu_a, menu_ns, &menu_s);
}

extern "C" void FUN_08290700() __attribute__((alias("_ZN9CVmgi_MatC1EP8sr_title")));
