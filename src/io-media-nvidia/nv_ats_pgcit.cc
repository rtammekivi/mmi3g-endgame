/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN10CAts_PgcitD1Ev,_ZN10CAts_PgcitD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV10CAts_Pgcit, 0x082c1114 - 8");

struct sr_title;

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

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct ap_hdr {
    unsigned short n;
    void load(sr_stream *p) throw(int) __asm__("FUN_0826f000");
};

struct CAts_Pgcit : CBase {
    ap_hdr hdr;
    unsigned id;
    unsigned sa;
    CAts_Pgcit(sr_title *o);
    void reset() throw() __asm__("FUN_0826ed60");
    int find(sr_stream *p, unsigned pgcn, unsigned *out) throw(int) __asm__("FUN_0826ed80");
    void load(sr_stream *p) throw(int) __asm__("FUN_0826ef20");
};

CAts_Pgcit::CAts_Pgcit(sr_title *o) : CBase(o)
{
    reset();
}

void CAts_Pgcit::reset() throw()
{
    id = 0;
    sa = 0;
}

int CAts_Pgcit::find(sr_stream *p, unsigned pgcn, unsigned *out) throw(int)
{
    if (pgcn == id) {
        *out = sa;
        return 0;
    }
    unsigned short n = p->u16();
    p->skip(6);
    for (unsigned short i = 0; i < n; i++) {
        unsigned cat = p->u32();
        unsigned ofs = p->u32();
        cat >>= 24;
        if ((cat & 127) == pgcn) {
            sa = ofs;
            id = pgcn;
            *out = ofs;
            return 0;
        }
    }
    id = 0;
    return 0x8000000a;
}

void CAts_Pgcit::load(sr_stream *p) throw(int)
{
    hdr.load(p);
}

void ap_hdr::load(sr_stream *const p) throw(int)
{
    n = p->u16();
    p->skip(6);
}

extern "C" void FUN_0826ed20() __attribute__((alias("_ZN10CAts_PgcitC2EP8sr_title")));
extern "C" void FUN_0826ed40() __attribute__((alias("_ZN10CAts_PgcitC1EP8sr_title")));
