/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN9CAtt_SrptD1Ev,_ZN9CAtt_SrptD0Ev,_ZN10CAott_SrptD1Ev,_ZN10CAott_SrptD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV9CAtt_Srpt, 0x082c109c - 8");
__asm__(".set _ZTV10CAott_Srpt, 0x082c1084 - 8");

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

struct at_att {
    unsigned char type;
    unsigned char ptts;
    unsigned char c;
    unsigned char pad3;
    unsigned len;
    unsigned char ats;
    unsigned char ttn;
    unsigned short pad10;
    unsigned sector;
};

struct CAtt_Srpt : CBase {
    unsigned short n;
    union {
        at_att tt[99];
    };
    CAtt_Srpt(sr_title *o);
    void load(sr_stream *p) throw(int) __asm__("FUN_0826e440");
    int find(int type, unsigned pos, at_att **out, unsigned *rem) __asm__("FUN_0826e660");
};

struct at_aott {
    unsigned char a;
    unsigned char b;
    unsigned short pad2;
    unsigned len;
    unsigned char c;
    unsigned char d;
    unsigned short pad10;
    unsigned sector;
};

struct CAott_Srpt : CBase {
    unsigned short n;
    union {
        at_aott tt[99];
    };
    CAott_Srpt(sr_title *o);
    void load(sr_stream *p) throw(int) __asm__("FUN_0826e740");
};

CAtt_Srpt::CAtt_Srpt(sr_title *o) : CBase(o)
{
}

void CAtt_Srpt::load(sr_stream *const p) throw(int)
{
    if ((n = p->u16()) > 99)
        throw (int)0x80000043;
    p->skip(2);
    for (unsigned i = 0; i < n; i++) {
        tt[i].type = p->byte();
        tt[i].ptts = p->byte();
        tt[i].c = p->byte();
        p->skip(1);
        tt[i].len = p->u32();
        tt[i].ats = p->byte();
        tt[i].ttn = p->byte();
        tt[i].sector = p->u32();
    }
}

int CAtt_Srpt::find(int type, unsigned pos, at_att **out, unsigned *rem)
{
    if (!pos || !out)
        goto fail;
    if (!rem)
        goto fail;
    *rem = pos;
    for (unsigned i = 0; i < n; i++) {
        if (type != (tt[i].type & 15))
            continue;
        if (*rem <= tt[i].ptts) {
            *out = &tt[i];
            return 0;
        }
        *rem -= tt[i].ptts;
    }
fail:
    return 0x8000000f;
}

CAott_Srpt::CAott_Srpt(sr_title *o) : CBase(o)
{
}

void CAott_Srpt::load(sr_stream *const p) throw(int)
{
    if ((n = p->u16()) > 99)
        throw (int)0x80000043;
    p->skip(2);
    for (unsigned i = 0; i < n; i++) {
        tt[i].a = p->byte();
        tt[i].b = p->byte();
        p->skip(2);
        tt[i].len = p->u32();
        tt[i].c = p->byte();
        tt[i].d = p->byte();
        tt[i].sector = p->u32();
    }
}

extern "C" void FUN_0826e400() __attribute__((alias("_ZN9CAtt_SrptC2EP8sr_title")));
extern "C" void FUN_0826e420() __attribute__((alias("_ZN9CAtt_SrptC1EP8sr_title")));
extern "C" void FUN_0826e700() __attribute__((alias("_ZN10CAott_SrptC2EP8sr_title")));
extern "C" void FUN_0826e720() __attribute__((alias("_ZN10CAott_SrptC1EP8sr_title")));
