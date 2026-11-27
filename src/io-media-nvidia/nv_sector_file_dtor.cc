/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZTV6FrSfDt=0x082b9728 _ZTV8FrSfBase=0x082b8984 _ZN6FrSfDt5CloseEv=0x0819dbc0 */
#include <vector>

struct FrSfDev {
    virtual int AddRef();
    virtual int Release();
};

template <class T> struct FrSfDtPtr {
    T *m_pT;
    ~FrSfDtPtr()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->Release();
        }
    }
};

struct FrSfEntry {
    int x0;
    int x4;
    int x8;
    int x12;
};

struct FrSfBase {
    virtual void key();
    virtual ~FrSfBase() {}
};

struct FrSfDt : FrSfBase {
    virtual void key2();
    int x4;
    std::vector<FrSfEntry> entries;
    FrSfDtPtr<FrSfDev> dev;
    int x24;
    int x28;
    unsigned size;
    unsigned start;
    unsigned pos;
    virtual ~FrSfDt();
    virtual int Close();
};

FrSfDt::~FrSfDt()
{
    Close();
}

__asm__(".set _ZTV6FrSfDt, d_082b9725 + 3\n\t.set _ZTV8FrSfBase, d_082b8945 + 0x3f\n\t.set _ZN6FrSfDt5CloseEv, FUN_0819dbc0");
extern "C" void FUN_0819d760(void)
    __attribute__((alias("_ZN6FrSfDtD2Ev")));
extern "C" void FUN_0819d8c0(void)
    __attribute__((alias("_ZN6FrSfDtD1Ev")));
extern "C" void FUN_0819da20(void)
    __attribute__((alias("_ZN6FrSfDtD0Ev")));
