/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZTV6FrDtTh=0x082b97d4 _ZTV4FrSb=0x082ab9c8 _ZTV9FrCbFixed=0x082b0b08 _ZN4FrCbD2Ev=0x08105f40 _ZN4FrThD2Ev=0x08167780 _ZN4FrTh4StopEv=0x081680e0 _ZN6FrM15cD1Ev=0x081a2460 _ZNSt10_List_baseI6FrNodeSaIS0_EE7__clearEv=0x081a22c0 */
#include <list>

struct FrNode {
    char d[0x108];
};

extern template class std::_List_base<FrNode, std::allocator<FrNode> >;

struct FrTh {
    virtual ~FrTh();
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
    void Stop();
    char pad[60];
};

struct FrSb {
    virtual void key();
    virtual ~FrSb() {}
    int x4;
    int x8;
    int x12;
};

struct FrCb {
    virtual ~FrCb();
    char pad[0x2c];
};

struct FrCbFixed : FrCb {
    virtual void key();
};

struct FrM15c {
    ~FrM15c();
    char pad[0x30];
};

struct FrDtUnk {
    virtual int AddRef();
    virtual int Release();
};

template <class T> struct FrDtPtr {
    T *m_pT;
    ~FrDtPtr()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->Release();
        }
    }
};

struct FrDtNotify {
    virtual void m0();
    virtual void Unregister(int id);
};

struct FrDtReg {
    int id;
    FrDtNotify *n;
};

struct FrDtTh : FrTh, FrSb {
    virtual void key2();
    std::list<FrNode> nodes;
    char pad84[0x15c - 84];
    FrM15c m15c;
    FrCbFixed bufs;
    char pad1bc[0x1e8 - 0x1bc];
    FrDtPtr<FrDtUnk> unk;
    FrDtReg reg;
    virtual ~FrDtTh();
};

__asm__(".set _ZTV6FrDtTh, d_082b97d3 + 1\n\t.set _ZTV4FrSb, d_082ab9c8\n\t.set _ZTV9FrCbFixed, d_082b0b08\n\t"
        ".set _ZN4FrCbD2Ev, FUN_08105f40\n\t.set _ZN4FrThD2Ev, FUN_08167780\n\t.set _ZN4FrTh4StopEv, FUN_081680e0\n\t"
        ".set _ZN6FrM15cD1Ev, FUN_081a2460\n\t.set _ZNSt10_List_baseI6FrNodeSaIS0_EE7__clearEv, FUN_081a22c0\n\t"
        ".global FUN_081a0300\n\t.global FUN_081a0500\n\t.global FUN_081a0700\n\t"
        ".set FUN_081a0300, _ZN6FrDtThD2Ev\n\t.set FUN_081a0500, _ZN6FrDtThD1Ev\n\t.set FUN_081a0700, _ZN6FrDtThD0Ev");

FrDtTh::~FrDtTh()
{
    Stop();
    if (FrDtNotify *n = reg.n) {
        register int id __asm__("r2");
        id = reg.id;
        if (id != -1) {
            n->Unregister(id);
            reg.id = -1;
        }
    }
}
