/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN7CSapptiD1Ev,_ZN7CSapptiD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV7CSappti, 0x082c3074 - 8");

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

extern const char sappti_id[] __asm__("d_082c305c");

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct CSappti : CBase {
    unsigned short n;
    unsigned char b;
    unsigned short c;
    CSappti(sr_title *o);
    void load(sr_stream *p) throw(int) __asm__("FUN_08290d20");
};

CSappti::CSappti(sr_title *o) : CBase(o)
{
}

void CSappti::load(sr_stream *const p) throw(int)
{
    p->check(sappti_id, 12);
    n = p->u16();
    b = p->byte();
    p->skip(1);
    c = p->u16();
}

extern "C" void FUN_08290d00() __attribute__((alias("_ZN7CSapptiC1EP8sr_title")));
