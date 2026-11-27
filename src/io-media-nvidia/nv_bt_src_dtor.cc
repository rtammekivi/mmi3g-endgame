/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN9CDemuxBtsD1Ev,_ZTv0_n20_N9CDemuxBtsD1Ev,_ZThn128_N9CDemuxBtsD1Ev,_ZThn8_N9CDemuxBtsD1Ev,_ZN9CDemuxBtsD0Ev,_ZTv0_n20_N9CDemuxBtsD0Ev,_ZThn128_N9CDemuxBtsD0Ev,_ZThn8_N9CDemuxBtsD0Ev,_ZThn128_N9CDemuxBts6NotifyEv -lsda=_ZN9CDemuxBtsD1Ev=d_0837be18,_ZN9CDemuxBtsD0Ev=d_0837be28 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 fclose=0x08045990 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fr_gthr_##x()
#include <string>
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

struct NvFile {
    FILE *fp;
    NvFile() : fp(0) {}
    ~NvFile()
    {
        if (fp) {
            fclose(fp);
            fp = 0;
        }
    }
};

struct NvSink;

struct CDemuxBts : CDemuxBase, CBuffersFixed::ICallback {
    NvSink *m_sink;
    NvFile m_file;
    NvPtr<NvBuf> m_ptr;
    std::string m_name;
    int m_fmt;
    int m_mode;
    int m_channels;
    int m_bits;
    int m_rate;
    CBuffersFixed m_queue;
    CDemuxBts();
    inline int Notify();
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN13CBuffersFixed9ICallbackE, 0x082ab9d0 - 8");
__asm__(".set _ZTV9CDemuxBts, 0x082af97c - 24");
__asm__(".set _ZTT9CDemuxBts, 0x082afa30");
__asm__(".set _ZTV13CBuffersFixed, 0x082b0b10 - 8");
__asm__(".set _ZN10CDemuxBaseC2Ev, FUN_080f6be0");
__asm__(".set _ZN10CDemuxBaseD2Ev, FUN_080f6fe0");
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");
__asm__(".set _ZN13CBuffersFixedC1EPNS_9ICallbackEi, FUN_08106b40");
__asm__(".set _ZN9CDemuxBts6NotifyEv, FUN_080f6280");

inline CDemuxBts::CDemuxBts() : m_channels(2), m_bits(16), m_rate(44100), m_queue(this, 0x140)
{
}

__attribute__((section(".gnu.linkonce.t.nv_bt_src_dtor"))) void nv_bt_src_dtor(void *p)
{
    new (p) CDemuxBts;
}

inline int CDemuxBts::Notify()
{
    return d13();
}
