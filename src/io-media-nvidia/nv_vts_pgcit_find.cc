/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".global FUN_08268700\n.set FUN_08268700, _ZN10CVts_Pgcit4findEP9sr_streamjjPj");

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
    virtual void seek(long long off);
};

struct CBase {
    sr_title *owner;
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct CVts_Pgcit : CBase {
    unsigned pgcn;
    unsigned mask;
    unsigned off;
    int find(sr_stream *p, unsigned n, unsigned m, unsigned *out) throw(int);
};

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
    p->seek(n << 3);
    unsigned cat = p->u32();
    unsigned o = p->u32();
    if (m != 0xffff) {
        if (__builtin_expect(((cat >> 20) & 3) == 1, 0)) {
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
