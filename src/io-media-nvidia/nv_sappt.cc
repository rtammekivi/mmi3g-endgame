/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN6CSapptD1Ev,_ZN6CSapptD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 memset=0x08045954 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV6CSappt, 0x082c1058 - 8");
__asm__(".set _ZTV7CSappti, 0x082c3074 - 8");
__asm__(".set _ZN7CSapptiC1EP8sr_title, FUN_08290d00");
__asm__(".set _ZN11CSappt_ElemC1Ev, FUN_0826e220");

extern "C" void *memset(void *, int, unsigned) throw();

struct sr_stream;

struct sr_title {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual sr_stream *open(unsigned file, unsigned ofs);
};

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct CSappti : CBase {
    unsigned short n;
    char pad10[6];
    CSappti(sr_title *o);
    ~CSappti() {}
    virtual void k();
    void load(sr_stream *p) __asm__("FUN_08290d20");
};

struct CSappt_Elem {
    unsigned char a;
    unsigned char b;
    char pad2[54];
    CSappt_Elem();
    void load(sr_stream *p) __asm__("FUN_0826e260");
};

struct CSappt : CBase {
    CSappti info;
    CSappt_Elem e[314];
    unsigned sel_a;
    unsigned sel_b;
    unsigned cur;
    CSappt(sr_title *o);
    void load(unsigned file, unsigned sector) throw(int) __asm__("FUN_0826dfa0");
    int select(unsigned a, unsigned b) __asm__("FUN_0826e100");
    int find() __asm__("FUN_0826e120");
};

CSappt::CSappt(sr_title *o) : CBase(o), info(o)
{
    cur = 0;
}

void CSappt::load(unsigned file, unsigned sector) throw(int)
{
    sr_stream *s = title()->open(file, sector << 3);
    info.load(s);
    cur = 0;
    memset(e, 0, sizeof e);
    for (unsigned i = 0; i < info.n; i++) {
        if (i > 313)
            break;
        e[i].load(s);
    }
}

int CSappt::select(unsigned a, unsigned b)
{
    sel_a = a;
    sel_b = b;
    return find();
}

int CSappt::find()
{
    for (unsigned i = 0; i < info.n; i++) {
        if (i <= 313 && e[i].a == sel_a && e[i].b == sel_b) {
            cur = i;
            return 0;
        }
    }
    cur = 0;
    return 0x8000000a;
}

extern "C" void FUN_0826dd60() __attribute__((alias("_ZN6CSapptC2EP8sr_title")));
extern "C" void FUN_0826de80() __attribute__((alias("_ZN6CSapptC1EP8sr_title")));
