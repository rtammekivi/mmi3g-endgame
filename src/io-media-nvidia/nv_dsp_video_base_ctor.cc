/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <pthread.h>
#pragma weak pthread_create
static inline int fr_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) fr_gthr_##x()
#include <string>
#include "dsp_media_video_base.h"

extern const char s_wait[] __asm__("s_082aa8e8");
extern const char s_open[] __asm__("s_082aa8f8");
extern const char s_close[] __asm__("s_082aa900");
extern const char s_abort[] __asm__("s_082aa908");
#define s_end ((const char *)0x082aa910)
extern const char s_configure[] __asm__("s_082aa914");
extern const char s_decode[] __asm__("s_082aa920");
#define s_empty ((const char *)0x082aa928)

static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV18CDspMediaVideoBase, 0x082aa658");
__asm__(".set _ZTT18CDspMediaVideoBase, 0x082aa7bc");
__asm__(".set _ZN15CMediaVideoBaseC2Ev, FUN_080dcca0");
__asm__(".set _ZN15CMediaVideoBaseD2Ev, FUN_080dd140");
__asm__(".global FUN_080d1d40\n.set FUN_080d1d40, _ZN18CDspMediaVideoBaseC2EPKcS1_");
__asm__(".global FUN_080d21e0\n.set FUN_080d21e0, _ZN18CDspMediaVideoBaseC1EPKcS1_");

CDspMediaVideoBase::CDspMediaVideoBase(const char *name, const char *tag)
    : m_name(name ? name : s_empty), m_tag(tag ? tag : s_empty), m_a(0), m_b(0), m_prof(nv_profiler()), m_id(-1)
{
    if (m_prof) {
        if (NV_SUCCEEDED(m_prof->Create(m_name.c_str(), &m_id))) {
            m_prof->SetCount(m_id, 7);
            m_prof->SetName(m_id, 0, s_wait);
            m_prof->SetName(m_id, 1, s_open);
            m_prof->SetName(m_id, 2, s_close);
            m_prof->SetName(m_id, 3, s_abort);
            m_prof->SetName(m_id, 4, s_end);
            m_prof->SetName(m_id, 5, s_configure);
            m_prof->SetName(m_id, 6, s_decode);
            m_prof->Enable(m_id, 0);
        }
    }
}
