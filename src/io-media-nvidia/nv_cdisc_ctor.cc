/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -linkonce= */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZTV6FrDtTh=0x082b97d4 _ZTV4FrSb=0x082ab9c8 _ZTV9FrCbFixed=0x082b0b08 _ZN4FrCbD2Ev=0x08105f40 _ZN4FrThD2Ev=0x08167780 _ZN4FrTh4StopEv=0x081680e0 _ZN6FrM15cD1Ev=0x081a2460 _ZNSt10_List_baseI6FrNodeSaIS0_EE7__clearEv=0x081a22c0 */
#include <list>
#include <string.h>

struct FrNode {
    char d[0x108];
};

extern template class std::_List_base<FrNode, std::allocator<FrNode> >;

struct FrTh {
    FrTh(const char *name, int prio, int x);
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
    void Create(int x);
    char pad[60];
};

struct FrSb {
    virtual void key();
    virtual ~FrSb() {}
};

struct FrCb {
    FrCb(FrSb *cb, int n);
    virtual ~FrCb();
    char pad[0x2c];
};

struct FrCbFixed : FrCb {
    FrCbFixed(FrSb *cb, int n);
    virtual void key();
};

struct FrM15c {
    FrM15c(unsigned n);
    ~FrM15c();
    char pad[0x30];
};

struct FrDtUnk {
    virtual int AddRef();
    virtual int Release();
};

template <class T> struct FrDtPtr {
    T *m_pT;
    FrDtPtr() : m_pT(0) {}
    ~FrDtPtr()
        {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->Release();
        }
    }
};

struct FrDtProf {
    virtual int Create(const char *name, int *id);
    virtual int Destroy(int id);
    virtual int SetCount(int id, int n);
    virtual int SetName(int id, int i, const char *name);
    virtual int Enable(int id, int on);
};

FrDtProf *nv_profiler() __asm__("FUN_080bde80");
int NvThreadPriority(int p) throw() __asm__("FUN_080a2900");

static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

extern const char s_cdisc[] __asm__("s_082b9830");
extern const char s_open[] __asm__("s_082b9838");
extern const char s_close[] __asm__("s_082b9844");
extern const char s_abort[] __asm__("s_082b9854");
extern const char s_play[] __asm__("s_082b9864");
extern const char s_xfer[] __asm__("s_082b9870");
extern const char s_sector[] __asm__("s_082b987c");
extern const char s_wait[] __asm__("s_082b9888");

struct FrDtTh : FrTh, FrSb {
    virtual void key2();
    int x4;
    int x8;
    int x12;
    std::list<FrNode> nodes;
    char name[256];
    unsigned x154;
    unsigned x158;
    FrM15c m15c;
    FrCbFixed bufs;
    char pad1bc[0x1e4 - 0x1bc];
    int x1e4;
    FrDtPtr<FrDtUnk> unk;
    int m_ctx;
    FrDtProf *m_prof;
    virtual ~FrDtTh();
    FrDtTh(int a, int b, int c);
};

__asm__(".set _ZTV6FrDtTh, d_082b97d3 + 1\n\t.set _ZTV4FrSb, d_082ab9c8\n\t.set _ZTV9FrCbFixed, d_082b0b08\n\t"
".set _ZN4FrCbD2Ev, FUN_08105f40\n\t.set _ZN4FrThD2Ev, FUN_08167780\n\t"
".set _ZN4FrThC2EPKcii, FUN_08166c80\n\t.set _ZN9FrCbFixedC1EP4FrSbi, FUN_08106b40\n\t"
".set _ZN6FrM15cC1Ej, FUN_081a2300\n\t.set _ZN4FrTh6CreateEi, FUN_08167fa0\n\t"
".set _ZN6FrM15cD1Ev, FUN_081a2460\n\t.set _ZNSt10_List_baseI6FrNodeSaIS0_EE7__clearEv, FUN_081a22c0\n\t"
".global FUN_0819fc40\n\t.global FUN_0819ffa0\n\t"
".set FUN_0819fc40, _ZN6FrDtThC2Eiii\n\t.set FUN_0819ffa0, _ZN6FrDtThC1Eiii");

FrDtTh::FrDtTh(int a, int b, int c)
: FrTh(s_cdisc, NvThreadPriority(6), 0), x4(a), x8(0), x12(0), x154(0), x158(0), m15c(8), bufs(this, b), x1e4(c)
{
    m_ctx = -1;
    m_prof = nv_profiler();
    strcpy(name, "");
    if (m_prof) {
        if (NV_SUCCEEDED(m_prof->Create(s_cdisc, &m_ctx))) {
            m_prof->SetCount(m_ctx, 7);
            m_prof->SetName(m_ctx, 0, s_open);
            m_prof->SetName(m_ctx, 1, s_close);
            m_prof->SetName(m_ctx, 2, s_abort);
            m_prof->SetName(m_ctx, 3, s_play);
            m_prof->SetName(m_ctx, 4, s_xfer);
            m_prof->SetName(m_ctx, 5, s_sector);
            m_prof->SetName(m_ctx, 6, s_wait);
            m_prof->Enable(m_ctx, 6);
        }
    }
    Create(0);
}
