/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fa_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fa_gthr_##x()
#include <string>
#include <vector>
#include <stdio.h>

extern const char nv_rc_expr[] __asm__("s_082b0ea0");
extern const char nv_rc_fmt[] __asm__("s_082b0ec4");
extern const char nv_rc_file[] __asm__("s_082b0ee4");
#include "nv_demux_base.h"
#include "nv_file_audio_class.h"

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN11CMediaAudio9ICallbackE, 0x082a9b2c - 8");
__asm__(".set _ZTVN6CDemux9ICallbackE, 0x082a9b08 - 8");
__asm__(".set _ZTVN9INvAvSync9ICallbackE, 0x082a6a9c - 8");
__asm__(".set _ZTV5CCdda, 0x082b0d74");
__asm__(".set _ZTT5CCdda, 0x082b0e64");
__asm__(".set _ZN11CMediaAudioD1Ev, FUN_080e0460");
__asm__(".global FUN_08108cc0\n.set FUN_08108cc0, _ZN5CCddaD2Ev");
__asm__(".global FUN_081093c0\n.set FUN_081093c0, _ZN5CCddaD1Ev");
__asm__(".global FUN_08109ac0\n.set FUN_08109ac0, _ZN5CCddaD0Ev");

struct INvmCdda : INvRefCount {
    virtual int c0() = 0;
    virtual int c1() = 0;
    virtual int c2() = 0;
    virtual int c3() = 0;
    virtual int c4() = 0;
    virtual int c5() = 0;
    virtual int c6() = 0;
    virtual int c7() = 0;
    virtual int c8() = 0;
    virtual int c9() = 0;
    virtual int c10() = 0;
    virtual int c11() = 0;
};

template <class T> struct NvUPtr {
    union { T *m_pT; };
    ~NvUPtr()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->Release();
        }
    }
};

class CCdda : public INvmCdda,
              INvRefCountImpl,
              CMediaAudio::ICallback,
              CDemux::ICallback,
              INvAvSync::ICallback {
public:
    CCdda();
    ~CCdda();
    int AddRef();
    int Release();
    int c0();
    int c1();
    int c2();
    int c3();
    int c4();
    int c5();
    int c6();
    int c7();
    int c8();
    int c9();
    int c10();
    int c11();
    int a0();
    int a1();
    int a2();
    int d0();
    int d1();
    int d2();
    int d3();
    int d4();
    int OnPtm(long long t);

private:
    int m_x24;
    int m_x28;
    NvPtr<INvAvSync> m_sink;
    NvUPtr<INvAvSync> m_dev;
    CMediaAudio m_audio;
    struct Toc {
        struct LL {
            long long m_total;
            std::vector<long long> m_starts;
            std::vector<long long> m_ends;
        } ll;
        int m_x70;
        std::vector<int> m_v74;
        std::vector<int> m_v80;
    } m_toc;
    CMediaAudio::Conf m_conf;
    int m_open;
    int m_track;
    long long m_start;
    int m_xfc[4];
    INvProfiler *m_prof;
    int m_id;
};

CCdda::~CCdda()
{
    if (m_prof && m_id != -1) {
        m_prof->Destroy(m_id);
        m_id = -1;
    }
}
