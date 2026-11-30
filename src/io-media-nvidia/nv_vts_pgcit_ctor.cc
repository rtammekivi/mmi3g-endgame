/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV10CVts_Pgcit, 0x082c0e6c - 8");

__asm__(".global FUN_082686a0\n.set FUN_082686a0, _ZN10CVts_PgcitC2EP8sr_title");
__asm__(".global FUN_082686c0\n.set FUN_082686c0, _ZN10CVts_PgcitC1EP8sr_title");
__asm__(".global FUN_082686e0\n.set FUN_082686e0, _ZN10CVts_Pgcit5resetEv");
struct sr_title;

struct sr_stream {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct CVts_Pgcit : CBase {
    unsigned pgcn;
    unsigned mask;
    unsigned off;
    CVts_Pgcit(sr_title *o);
    void reset() throw();
    int find(sr_stream *p, unsigned n, unsigned m, unsigned *out) throw(int);
};

CVts_Pgcit::CVts_Pgcit(sr_title *o) : CBase(o)
{
    reset();
}

void CVts_Pgcit::reset() throw()
{
    pgcn = 0;
    mask = 0;
    off = 0;
}

