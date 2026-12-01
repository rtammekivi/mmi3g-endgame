/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fr_gthr_##x()
#include <string>

extern const char nv_rc_expr[] __asm__("s_082b8fec");
extern const char nv_rc_fmt[] __asm__("s_082b9010");
extern const char nv_rc_file[] __asm__("s_082b9030");

#include "dsp_encode_audio_base.h"

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV19CDspEncodeAudioBase, 0x082b8f10");
__asm__(".set _ZTT19CDspEncodeAudioBase, 0x082b8f68");
__asm__(".set _ZTV16CEncodeAudioBase, 0x082adbe8");
__asm__(".set _ZTT16CEncodeAudioBase, 0x082adc40");
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");
__asm__(".set _ZN8CNvEventD1Ev, FUN_081659a0");
__asm__(".set _ZTVN13CBuffersFixed9ICallbackE, 0x082ab9d0 - 8");
__asm__(".set _ZTV13CBuffersFixed, 0x082b0b10 - 8");
__asm__(".global FUN_08190520\n.set FUN_08190520, _ZN19CDspEncodeAudioBaseD2Ev");
__asm__(".global FUN_08190d00\n.set FUN_08190d00, _ZN19CDspEncodeAudioBaseD1Ev");
__asm__(".global FUN_081914a0\n.set FUN_081914a0, _ZN19CDspEncodeAudioBaseD0Ev");

CDspEncodeAudioBase::~CDspEncodeAudioBase()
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
