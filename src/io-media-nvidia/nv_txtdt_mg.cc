/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN9CTxtdt_MgD1Ev,_ZN9CTxtdt_MgD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV9CTxtdt_Mg, 0x082c0f00 - 8");

struct sr_ctx {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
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
    virtual void txt_find(char *id, unsigned n, unsigned len, int *found);
    virtual void txt_done();
};

struct sr_title {
    virtual void v0();
    virtual void v1();
    virtual sr_ctx *ctx();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int *get();
};

struct sr_stream {
    virtual void v0();
    virtual void v1();
    virtual void read_txt(int h, unsigned len);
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
    virtual void v14();
    virtual void seek(unsigned off, int whence);
};

struct vt_disc {
    char d[108];
    unsigned txtdt;
};
vt_disc *vt_disc_of(int *t) __asm__("FUN_08205ac0");

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct CTxtdt_Mg : CBase {
    char d[8];
    CTxtdt_Mg(sr_title *o);
    void load(sr_stream *p) throw(int) __asm__("FUN_082693c0");
};

CTxtdt_Mg::CTxtdt_Mg(sr_title *o) : CBase(o)
{
}

void CTxtdt_Mg::load(sr_stream *const p) throw(int)
{
    if (!vt_disc_of(title()->get())->txtdt)
        return;
    char id[13];
    p->bytes(id, 12);
    id[12] = 0;
    p->skip(2);
    unsigned short n = p->u16();
    unsigned len = p->u32();
    int found = 0;
    title()->ctx()->txt_find(id, n, len + 1, &found);
    if (!found)
        return;
    p->seek(0, 0);
    p->read_txt(found, len + 1);
    title()->ctx()->txt_done();
}

extern "C" void FUN_082693a0() __attribute__((alias("_ZN9CTxtdt_MgC1EP8sr_title")));
