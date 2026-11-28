/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 _ZNSs20_S_empty_rep_storageE=0x083805e8 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fa_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fa_gthr_##x()
#include <string>
#include <stdio.h>

extern const char nv_rc_expr[] __asm__("s_082a97b8");
extern const char nv_rc_fmt[] __asm__("s_082a97dc");
extern const char nv_rc_file[] __asm__("s_082a97fc");
#include "nv_demux_base.h"
#include "nv_file_audio_class.h"

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV13INvmFileAudio, 0x082a9b40");
__asm__(".set _ZTVN11CMediaAudio9ICallbackE, 0x082a9b2c - 8");
__asm__(".set _ZTVN6CDemux9ICallbackE, 0x082a9b08 - 8");
__asm__(".set _ZTVN9INvAvSync9ICallbackE, 0x082a6a9c - 8");
__asm__(".set _ZTV10CFileAudio, 0x082a9698");
__asm__(".set _ZTT10CFileAudio, 0x082a977c");
__asm__(".set _ZN6CDemuxD1Ev, FUN_081058e0");
__asm__(".set _ZN11CMediaAudioD1Ev, FUN_080e0460");
__asm__(".global FUN_080cba60\n.set FUN_080cba60, _ZN10CFileAudioD2Ev");
__asm__(".global FUN_080cbec0\n.set FUN_080cbec0, _ZN10CFileAudioD1Ev");
__asm__(".global FUN_080cc320\n.set FUN_080cc320, _ZN10CFileAudioD0Ev");

CFileAudio::~CFileAudio()
{
    if (m_prof && m_id != -1) {
        m_prof->Destroy(m_id);
        m_id = -1;
    }
}
