/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fr_gthr_##x()
#include <string>

extern const char nv_rc_expr[] __asm__("s_082b8d34");
extern const char nv_rc_fmt[] __asm__("s_082b8d58");
extern const char nv_rc_file[] __asm__("s_082b8d78");

#include "dsp_media_audio_base.h"

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN8INvAudio9ICallbackE, 0x082ab9e4 - 8");
__asm__(".set _ZTV15CMediaAudioBase, 0x082ad784");
__asm__(".set _ZTV18CDspMediaAudioBase, 0x082b8b20");
__asm__(".set _ZTT18CDspMediaAudioBase, 0x082b8c84");
__asm__(".set _ZN6CMediaD2Ev, FUN_080e0c80");
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");
__asm__(".set _ZN8CNvEventD1Ev, FUN_081659a0");
__asm__(".set _ZTVN13CBuffersFixed9ICallbackE, 0x082ab9d0 - 8");
__asm__(".set _ZTV13CBuffersFixed, 0x082b0b10 - 8");
__asm__(".global FUN_0818d420\n.set FUN_0818d420, _ZN18CDspMediaAudioBaseD2Ev");
__asm__(".global FUN_0818dd00\n.set FUN_0818dd00, _ZN18CDspMediaAudioBaseD1Ev");
__asm__(".global FUN_0818e580\n.set FUN_0818e580, _ZN18CDspMediaAudioBaseD0Ev");

CDspMediaAudioBase::~CDspMediaAudioBase()
{
    if (m_b) {
        m_b->Stop();
        m_b->Close();
        if (m_b)
            m_b->Release();
        m_b = 0;
    }
    if (m_prof && m_id != -1) {
        m_prof->Destroy(m_id);
        m_id = -1;
    }
}
