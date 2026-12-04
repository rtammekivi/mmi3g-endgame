/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".global FUN_08268080\n.set FUN_08268080, _ZN10CVts_Tmapt4loadEP9sr_streamj");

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
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct CVts_Tmapt : CBase {
    int vts;
    unsigned unit : 8;
    unsigned short count;
    unsigned map[0x1000];
    CVts_Tmapt(sr_title *o);
    void load(sr_stream *p, unsigned n) throw(int);
};

void CVts_Tmapt::load(sr_stream *p, unsigned n) throw(int)
{
    if (n == vts)
        return;
    unsigned nr = p->u16();
    p->skip(6);
    if (n > nr)
        return;
    p->seek((n + 1) * 4);
    unsigned off = p->u32();
    p->seek(off);
    unit = p->byte();
    p->skip(1);
    count = p->u16();
    if (count > 0x1000)
        count = 0x1000;
    for (unsigned i = 0; i < count; i++)
        map[i] = p->u32();
}

