/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN5CPgciD1Ev,_ZN5CPgciD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV5CPgci, 0x082c0fa8 - 8");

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
    virtual void skip(unsigned n);
};

struct pc_pos {
    unsigned short vob;
    unsigned char cell;
    unsigned char pad;
};

struct pc_posit {
    pc_pos e[1];
    void load(sr_stream *p, unsigned n) throw(int) __asm__("FUN_0826c140");
};

void pc_posit::load(sr_stream *p, unsigned n) throw(int)
{
    for (unsigned i = 0; i < n; i++) {
        e[i].vob = p->u16();
        p->skip(1);
        e[i].cell = p->byte();
    }
}

struct CBase {
    void *owner;
    virtual ~CBase() {}
    virtual void o2() {}
    virtual void o3() {}
};

struct CPgci : CBase {
    char d[0x5fc];
};

inline void *operator new(unsigned, void *p) { return p; }

template <int N> void pgci_mk(void *p) { new (p) CPgci; }
template void pgci_mk<0>(void *);
