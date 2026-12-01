/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN9CAts_PgciD1Ev,_ZN9CAts_PgciD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV9CAts_Pgci, 0x082c1148 - 8");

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
    virtual unsigned char bits(int n);
    virtual void v10();
    virtual void v11();
    virtual void skip(int n);
};

struct ae_ent {
    unsigned char x0;
    unsigned char x1;
    unsigned char x2;
    unsigned x4;
    unsigned char b8;
    unsigned char b9;
    unsigned char b10;
    unsigned char b11;
    void load(sr_stream *p) throw(int) __asm__("FUN_08270000");
};

void ae_ent::load(sr_stream *const p) throw(int)
{
    x0 = p->byte();
    p->skip(1);
    x1 = p->byte();
    x2 = p->byte();
    x4 = p->u32();
    b8 = p->bits(4);
    b9 = p->bits(4);
    b10 = p->bits(4);
    b11 = p->bits(4);
}

struct CBase {
    void *owner;
    virtual ~CBase() {}
    virtual void o2() {}
    virtual void o3() {}
};

struct CAts_Pgci : CBase {
    char d[0x4b30 + 0x17a8 - 8];
};

inline void *operator new(unsigned, void *p) { return p; }

template <int N> void ae_mk(void *p) { new (p) CAts_Pgci; }
template void ae_mk<0>(void *);
