/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN9CAtsi_MatD1Ev,_ZN9CAtsi_MatD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV9CAtsi_Mat, 0x082c30b4 - 8");

struct sr_title;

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
};

extern const char atsi_mat_id[] __asm__("d_082c309c");

struct ifo_bytes16 {
    unsigned char d[16];
    void load(sr_stream *p) throw(int) __asm__("FUN_08260120");
};

struct ifo_bytes18 {
    unsigned char d[18];
    void load(sr_stream *p) throw(int) __asm__("FUN_08260220");
};

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct CAtsi_Mat : CBase {
    unsigned last;
    unsigned vob;
    unsigned vob2;
    unsigned pgcit;
    ifo_bytes16 audio[8];
    ifo_bytes18 sub[16];
    CAtsi_Mat(sr_title *o);
    void load(sr_stream *p) throw(int) __asm__("FUN_08290ec0");
};

CAtsi_Mat::CAtsi_Mat(sr_title *o) : CBase(o)
{
}

void CAtsi_Mat::load(sr_stream *const p) throw(int)
{
    p->check(atsi_mat_id, 12);
    p->skip(0xb4);
    last = p->u32();
    unsigned v = p->u32();
    vob = last ? 0 : v;
    vob2 = last ? v : 0;
    p->skip(4);
    pgcit = p->u32();
    p->skip(48);
    for (unsigned i = 0; i < 8; i++)
        audio[i].load(p);
    for (unsigned i = 0; i < 16; i++)
        sub[i].load(p);
}

extern "C" void FUN_08290ea0() __attribute__((alias("_ZN9CAtsi_MatC1EP8sr_title")));
