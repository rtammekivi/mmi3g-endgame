/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 */
__asm__(".set _ZTV6fo_dev, 0x082b84d4 - 8");
__asm__(".set _ZTV5fo_i0, 0x082b89cc - 8");
__asm__(".set _ZTV5fo_i1, 0x082ae54c - 8");
__asm__(".set _ZTV5fo_i2, 0x082b8a80 - 8");
__asm__(".set _ZTV5fo_i3, 0x082b896c - 8");
__asm__(".set _ZTV5fo_i4, 0x082a9b2c - 8");
__asm__(".set _ZTV5fo_i5, 0x082b8950 - 8");
__asm__(".set _ZTV7fo_list, 0x082b898c - 8");
__asm__(".set _ZTV8fo_lists, 0x082b9550 - 8");
__asm__(".set _ZN8fo_nodesD1Ev, FUN_0819b1a0");
__asm__(".set _ZN7fo_baseD1Ev, FUN_081a0500");
__asm__(".set _ZN7fo_m23cD1Ev, FUN_08195440");
__asm__(".set _ZN7fo_m3e4D1Ev, FUN_080de800");
__asm__(".set _ZN7fo_m400D1Ev, FUN_080e0460");
__asm__(".set _ZN7fo_m428D1Ev, FUN_08192d80");
__asm__(".global FUN_08186c00\n.set FUN_08186c00, _ZN6fo_devD2Ev\n"
        ".global FUN_08186f00\n.set FUN_08186f00, _ZN6fo_devD1Ev\n"
        ".global FUN_08187200\n.set FUN_08187200, _ZN6fo_devD0Ev");

#define V4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#define V16(p) V4(p##a) V4(p##b) V4(p##c) V4(p##d)

struct fo_tracer {
    virtual void m0();
    virtual int End(int ctx);
};

struct fo_trace_cfg {
    int pad;
    fo_tracer *tracer;
    int ctx;
};

struct fo_i0 {
    virtual void k();
    virtual ~fo_i0() {}
};

struct fo_i1 {
    virtual void k();
    virtual ~fo_i1() {}
    V4(x)
};

struct fo_i2 {
    virtual void k();
    virtual ~fo_i2() {}
};

struct fo_i3 {
    virtual void k();
    virtual ~fo_i3() {}
    virtual void x0(), x1(), x2();
};

struct fo_i4 {
    virtual void k();
    virtual ~fo_i4() {}
    virtual void x0(), x1();
};

struct fo_i5 {
    virtual void k();
    virtual ~fo_i5() {}
};

struct fo_base {
    ~fo_base();
    int d;
};

struct fo_list {
    virtual void k();
    ~fo_list() {}
};

struct fo_nodes {
    ~fo_nodes();
    int d;
};

struct fo_lists : fo_list {
    virtual void k2();
    ~fo_lists() {}
    fo_nodes nodes;
};

struct fo_m23c {
    ~fo_m23c();
    int d;
};

struct fo_ref {
    virtual void r0();
    virtual void Release();
};

struct fo_ptr {
    fo_ref *p;
    ~fo_ptr()
    {
        fo_ref *t = p;
        if (t) {
            p = 0;
            t->Release();
        }
    }
};

struct fo_m3e4 {
    ~fo_m3e4();
    int d;
};

struct fo_m400 {
    ~fo_m400();
    int d;
};

struct fo_m428 {
    ~fo_m428();
    int d;
};

struct fo_dev : fo_i0, fo_i1, fo_i2, fo_i3, fo_i4, fo_i5 {
    int x18;
    int x1c;
    fo_base base;
    char pad24[0x218 - 0x24];
    fo_lists lists;
    char pad220[0x23c - 0x220];
    fo_m23c m23c;
    char pad240[0x3e0 - 0x240];
    fo_ptr ptr;
    fo_m3e4 m3e4;
    char pad3e8[0x400 - 0x3e8];
    fo_m400 m400;
    char pad404[0x428 - 0x404];
    fo_m428 m428;
    char pad42c[0x117c - 0x42c];
    fo_trace_cfg trace;
    virtual void key();
    virtual ~fo_dev();
    V16(a) V16(b) V16(c) V4(d)
    virtual void e0(), e1(), e2();
};

fo_dev::~fo_dev()
{
    if (trace.tracer && trace.ctx != -1) {
        trace.tracer->End(trace.ctx);
        trace.ctx = -1;
    }
}
