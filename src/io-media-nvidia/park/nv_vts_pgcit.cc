/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN10CVts_PgcitD1Ev,_ZN10CVts_PgcitD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV10CVts_Pgcit, 0x082c0e6c - 8");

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

int CVts_Pgcit::find(sr_stream *p, unsigned n, unsigned m, unsigned *out) throw(int)
{
    if (n == pgcn && m == mask) {
        *out = off;
        return 0;
    }
    unsigned nr = p->u16();
    p->skip(6);
    if (__builtin_expect(n > nr, 0))
        return 0x8000000f;
    p->seek(n << 3, 0);
    unsigned cat = p->u32();
    unsigned o = p->u32();
    if (m != 0xffff) {
        if (((cat >> 20) & 3) == 1) {
            while (!(m & cat & 0xffff)) {
                if (((cat >> 20) & 3) != 1)
                    return 0x80000043;
                cat = p->u32();
                o = p->u32();
                if (m & cat & 0xffff)
                    break;
                if (((cat >> 22) & 3) == 3)
                    return 0x8000002d;
            }
        } else if (!(m & cat & 0xffff))
            return 0x8000002d;
    }
    pgcn = n;
    mask = m;
    off = o;
    *out = o;
    return 0;
}

extern "C" void FUN_082686c0() __attribute__((alias("_ZN10CVts_PgcitC1EP8sr_title")));
