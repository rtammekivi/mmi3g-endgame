/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 stat=0x08045bf4 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gu_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gu_gthr_##x()
#include <string>
#include <map>

struct NvCss;
NvCss *nv_css_get(void) __asm__("FUN_080c6f60");

struct IFile {
    virtual ~IFile() {}
    virtual int f0() = 0;
    virtual int f1() = 0;
    virtual int f2() = 0;
    virtual int f3() = 0;
    virtual int f4() = 0;
    virtual int f5() = 0;
    virtual int f6() = 0;
    virtual int f7();
    virtual int f8();
    virtual int f9() = 0;
    virtual int f10() = 0;
    virtual int f11() = 0;
};

struct StrmBuf {
    ~StrmBuf();
    char d[0x40];
};

struct CNvUdfBase {
    virtual ~CNvUdfBase() {}
    virtual int u0() = 0;
};

struct CNvUdf : CNvUdfBase {
    struct ICallback {
        virtual ~ICallback() {}
        virtual int p8() = 0;
    };
    virtual ~CNvUdf() {}
    int u0();
    ICallback *m_cb;
    StrmBuf m_buf;
};

struct INvRc {
    virtual int AddRef() = 0;
    virtual int Release() = 0;
};

template <class T> struct NvPtr {
    T *m_pT;
    NvPtr() : m_pT(0) {}
    ~NvPtr()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->Release();
        }
    }
};

struct DvdEntry {
    char d[288 - 4];
};

class CFileDvd : public IFile, CNvUdf::ICallback {
public:
    virtual int g0();
    ~CFileDvd();
    int f0();
    int f1();
    int f2();
    int f3();
    int f4();
    int f5();
    int f6();
    int f9();
    int f10();
    int f11();
    int Close() __asm__("FUN_08196980");
    int p8();
    virtual int g1();
    virtual int g2();
    virtual int g3();
    virtual int g4();

private:
    NvCss *m_css;
    std::string m_path;
    NvPtr<INvRc> m_x10;
    NvPtr<INvRc> m_x14;
    int m_x18;
    int m_x1c;
    int m_x20[4];
    std::map<int, DvdEntry> m_map;
    CNvUdf m_udf;
};

__asm__(".set _ZTV8CFileDvd, 0x082b92dc");
__asm__(".set _ZTV5IFile, 0x082b8984");
__asm__(".set _ZTVN6CNvUdf9ICallbackE, 0x082a8c18 - 8");
__asm__(".set _ZNSt8_Rb_treeIiSt4pairIKi8DvdEntryESt10_Select1stIS3_ESt4lessIiESaIS3_EE8_M_eraseEPSt13_Rb_tree_nodeIS3_E, FUN_08197da0");

__asm__(".set _ZTV10CNvUdfBase, 0x082a8c2c - 8");
__asm__(".set _ZTV6CNvUdf, 0x082b827c - 8");
__asm__(".set _ZN7StrmBufD1Ev, FUN_08182a40");
__asm__(".global FUN_08194fe0\n.set FUN_08194fe0, _ZN8CFileDvdD2Ev");
__asm__(".global FUN_08195440\n.set FUN_08195440, _ZN8CFileDvdD1Ev");
__asm__(".global FUN_081958a0\n.set FUN_081958a0, _ZN8CFileDvdD0Ev");

CFileDvd::~CFileDvd()
{
    Close();
}
