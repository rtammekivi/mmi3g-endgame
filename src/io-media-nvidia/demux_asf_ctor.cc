/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fr_gthr_##x()
#include <string>
#include <map>
#include <stdio.h>

extern const char nv_rc_expr[] __asm__("s_082afae0");
extern const char nv_rc_fmt[] __asm__("s_082afb04");
extern const char nv_rc_file[] __asm__("s_082afb24");
#include "nv_demux_base.h"

struct NvBuf : INvRefCount {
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

struct FqEv {
    int x[6];
    FqEv();
    ~FqEv();
};

struct CNvAsfParser {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void m0() = 0;
        virtual void m1() {};
        virtual void m2() {};
        virtual void m3() {};
        virtual void m4() {};
        virtual void m5() {};
        virtual void m6() {};
        virtual void m7() {};
        virtual void m8() {};
        virtual void m9() {};
        virtual void m10() {};
        virtual void m11() {};
        virtual void m12() {};
        virtual void m13() {};
        virtual void m14() {};
        virtual void m15() {};
        virtual void m16() {};
        virtual void m17() {};
        virtual void m18() {};
        virtual void m19() {};
        virtual void m20() {};
        virtual void m21() {};
        virtual void m22() {};
        virtual void m23() {};
        virtual void m24() {};
        virtual void m25() {};
        virtual void m26() {};
        virtual void m27() {};
        virtual void m28() {};
        virtual void m29() {};
        virtual void m30() {};
        virtual void m31() {};
        virtual void m32() {};
        virtual void m33() {};
        virtual void m34() {};
        virtual void m35() {};
        virtual void m36() {};
        virtual void m37() {};
        virtual void m38() {};
        virtual void m39() {};
        virtual void m40() {};
        virtual void m41() {};
    };
    CNvAsfParser();
    ~CNvAsfParser();
    virtual void key();
    char pad[0x1d0];
};

struct CBuffersReference {
    struct ICallback {
        virtual ~ICallback() {}
        virtual int Notify() = 0;
    };
};

struct CNvAesEncryption {
    CNvAesEncryption();
    ~CNvAesEncryption();
    virtual void key();
    char pad[0x208];
};

struct NvAsfIndex {
    unsigned long long interval;
    unsigned count;
    unsigned *entries;
    ~NvAsfIndex()
    {
        if (entries)
            delete[] entries;
        entries = 0;
    }
};

struct NvAsfBlob {
    char d[0x51c];
};

struct CNvMutex {
    int d[2];
    CNvMutex();
    ~CNvMutex();
};

struct CBuffersHeap : CBuffers {
    struct ICallback {
        virtual ~ICallback() {}
        virtual int Notify() = 0;
    };
    CBuffersHeap(ICallback *cb, int size, int n);
    virtual void HeapKey();
    int b;
    CNvMutex mutex;
};

struct CDemuxAsf : CDemuxBase, CNvAsfParser::ICallback, CBuffersHeap::ICallback, CBuffersReference::ICallback {
    int m_x8c;
    CNvAsfParser m_parser;
    FqEv m_ev;
    int m_x27c;
    int m_x280;
    long long m_x284;
    int m_x28c;
    long long m_x290;
    std::string m_name;
    int m_x29c;
    int m_x2a0;
    CBuffersHeap m_queue;
    int m_x304;
    int m_x308;
    NvPtr<NvBuf> m_buf0;
    NvPtr<NvBuf> m_buf1;
    NvPtr<NvBuf> m_buf2;
    NvPtr<NvBuf> m_buf3;
    std::map<int, NvAsfBlob> m_map;
    int m_x328[17];
    CNvAesEncryption m_aes;
    NvAsfIndex m_index;
    int m_x588;
    CDemuxAsf();
    void m0();
    void m1();
    void m3();
    void m4();
    void m13();
    void m19();
    void m25();
    void m31();
    void m32();
    void m33();
    void m36();
    void m37();
    void m38();
    int Notify();
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN12CNvAsfParser9ICallbackE, 0x082b229c - 8");
__asm__(".set _ZTVN17CBuffersReference9ICallbackE, 0x082ae8b8 - 8");
__asm__(".set _ZTVN12CBuffersHeap9ICallbackE, 0x082aec18 - 8");
__asm__(".set _ZTV9CDemuxAsf, 0x082b02ac - 24");
__asm__(".set _ZTT9CDemuxAsf, 0x082b0460");
__asm__(".set _ZN10CDemuxBaseC2Ev, FUN_080f6be0");
__asm__(".set _ZN10CDemuxBaseD2Ev, FUN_080f6fe0");
__asm__(".set _ZN12CNvAsfParserC1Ev, FUN_08117420");
__asm__(".set _ZN12CNvAsfParserD1Ev, thunk_FUN_08117500");
__asm__(".set _ZN16CNvAesEncryptionC1Ev, FUN_08183de0");
__asm__(".set _ZN16CNvAesEncryptionD1Ev, FUN_08183e20");
__asm__(".set _ZN4FqEvC1Ev, FUN_0819ab40");
__asm__(".set _ZN4FqEvD1Ev, FUN_0819b1a0");
__asm__(".set _ZN12CBuffersHeapC1EPNS_9ICallbackEii, FUN_08106dc0");
__asm__(".set _ZNSt8_Rb_treeIiSt4pairIKi9NvAsfBlobESt10_Select1stIS3_ESt4lessIiESaIS3_EE8_M_eraseEPSt13_Rb_tree_nodeIS3_E, FUN_08103620");
__asm__(".set _ZTV12CBuffersHeap, 0x082b0af0");
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".global FUN_080fa240\n.set FUN_080fa240, _ZN9CDemuxAsfC2Ev");
__asm__(".global FUN_080fa7a0\n.set FUN_080fa7a0, _ZN9CDemuxAsfC1Ev");

CDemuxAsf::CDemuxAsf() : m_x284(0), m_x28c(0), m_x290(0), m_queue(this, 0x140, 1)
{
    m_index.entries = 0;
}
