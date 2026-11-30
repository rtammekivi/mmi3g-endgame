/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -linkonce= */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fr_gthr_##x()
#include <string>
#include "dsp_media_video_base.h"

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV18CDspMediaVideoBase, 0x082aa658");
__asm__(".set _ZTT18CDspMediaVideoBase, 0x082aa7bc");
__asm__(".set _ZN15CMediaVideoBaseD2Ev, FUN_080dd140");
__asm__(".global FUN_080d2660\n.set FUN_080d2660, _ZN18CDspMediaVideoBaseD2Ev");
__asm__(".global FUN_080d2b20\n.set FUN_080d2b20, _ZN18CDspMediaVideoBaseD1Ev");
__asm__(".global FUN_080d2fe0\n.set FUN_080d2fe0, _ZN18CDspMediaVideoBaseD0Ev");

CDspMediaVideoBase::~CDspMediaVideoBase()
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
