/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: fprintf=0x0804557c sprintf=0x08045aec _Stderr=0x08380678 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int cc_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) cc_gthr_##x()
#include <string>
#include <vector>
#include <stdio.h>

extern const char nv_rc_expr[] __asm__("s_082b0ea0");
extern const char nv_rc_fmt[] __asm__("s_082b0ec4");
extern const char nv_rc_file[] __asm__("s_082b0ee4");
#include "nv_demux_base.h"
#define NvPtr NvPtrFa
#include "nv_file_audio_class.h"
#undef NvPtr

extern const char s_cd_name[] __asm__("s_082b0f04");
extern const char s_cd_m_pt[] __asm__("s_082b0f0c");
extern const char s_cd_nvptr_h[] __asm__("s_082b0f14");
extern const char s_cd_open[] __asm__("s_082b0f2c");
extern const char s_cd_close[] __asm__("s_082b0f34");
extern const char s_cd_set_audio_conf[] __asm__("s_082b0f3c");
extern const char s_cd_configure[] __asm__("s_082b0f4c");
extern const char s_cd_get_info[] __asm__("s_082b0f58");
extern const char s_cd_play_start[] __asm__("s_082b0f60");
extern const char s_cd_play_stop[] __asm__("s_082b0f6c");
extern const char s_cd_set_speed[] __asm__("s_082b0f78");
extern const char s_cd_set_position_track[] __asm__("s_082b0f84");
extern const char s_cd_set_position_disc[] __asm__("s_082b0f98");
extern const char s_cd_set_position[] __asm__("s_082b0fa8");
extern const char s_cd_wait[] __asm__("s_082b0fb4");

INvProfiler *nv_profiler() __asm__("FUN_080bde80");
int NvAvSyncCreate(INvAvSync **p) __asm__("FUN_08179f40");

static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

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
    T **operator&()
    {
        (!m_pT) || (fprintf(_Stderr, nv_rc_fmt, s_cd_nvptr_h, 106, s_cd_m_pt) && --*(volatile int *)0);
        return &m_pT;
    }
};

template <class T> struct NvUPtr {
    union { T *m_pT; };
    NvUPtr() : m_pT(0) {}
    ~NvUPtr()
    {
        T *p = m_pT;
        if (p) {
            m_pT = 0;
            p->Release();
        }
    }
};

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

static inline void cd_vec_free(std::vector<int> *p) { p->~vector(); }
struct CdToc {
    struct LL {
        long long m_total;
        std::vector<long long> m_starts;
        std::vector<long long> m_ends;
    } m_ll;
    int m_x20;
    std::vector<int> m_v24;
    std::vector<int> m_v30;
    CdToc() { reset(); }
    void reset() __asm__("FUN_081a2840");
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
    NvPtr<INvAvSync> m_clock;
    NvUPtr<INvAvSync> m_demux;
    CMediaAudio m_audio;
    CdToc m_toc;
    CMediaAudio::Conf m_conf;
    int m_open;
    int m_track;
    long long m_start;
    long long m_pos;
    float m_speed;
    float m_saved;
    INvProfiler *m_prof;
    int m_id;
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN11CMediaAudio9ICallbackE, 0x082a9b2c - 8");
__asm__(".set _ZTVN6CDemux9ICallbackE, 0x082a9b08 - 8");
__asm__(".set _ZTVN9INvAvSync9ICallbackE, 0x082a6a9c - 8");
__asm__(".set _ZTV8INvmCdda, 0x082b1334 - 8");
__asm__(".set _ZTV5CCdda, 0x082b0d74");
__asm__(".set _ZTT5CCdda, 0x082b0e64");
__asm__(".set _ZN11CMediaAudioC1Ev, FUN_080e0400");
__asm__(".set _ZN11CMediaAudioD1Ev, FUN_080e0460");
__asm__(".set _ZN11CMediaAudio4ConfC1Ev, FUN_080e0280");
__asm__(".set _ZNSt6vectorIiSaIiEED1Ev, FUN_0810de20");
__asm__(".global FUN_08107bc0\n.set FUN_08107bc0, _ZN5CCddaC2Ev");
__asm__(".global FUN_08108440\n.set FUN_08108440, _ZN5CCddaC1Ev");

CCdda::CCdda()
    : m_x24(0), m_x28(0), m_open(0), m_track(0), m_start(0x7fffffffffffffffLL), m_speed(1.0f),
      m_prof(nv_profiler()), m_id(-1)
{
    char name[128];
    sprintf(name, s_cd_name, this);
    if (m_prof) {
        if (NV_SUCCEEDED(m_prof->Create(name, &m_id))) {
            m_prof->SetCount(m_id, 12);
            m_prof->SetName(m_id, 0, s_cd_open);
            m_prof->SetName(m_id, 1, s_cd_close);
            m_prof->SetName(m_id, 2, s_cd_set_audio_conf);
            m_prof->SetName(m_id, 3, s_cd_configure);
            m_prof->SetName(m_id, 4, s_cd_get_info);
            m_prof->SetName(m_id, 5, s_cd_play_start);
            m_prof->SetName(m_id, 6, s_cd_play_stop);
            m_prof->SetName(m_id, 7, s_cd_set_speed);
            m_prof->SetName(m_id, 8, s_cd_set_position_track);
            m_prof->SetName(m_id, 9, s_cd_set_position_disc);
            m_prof->SetName(m_id, 10, s_cd_set_position);
            m_prof->SetName(m_id, 11, s_cd_wait);
            m_prof->Enable(m_id, 11);
        }
    }
    NvAvSyncCreate(&m_clock);
}
