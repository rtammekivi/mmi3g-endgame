/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 */
#include <list>
#include <algorithm>
#include <vector>
extern const char nv_rc_expr[] __asm__("s_082a6a20");
extern const char nv_rc_fmt[] __asm__("s_082a6a44");
extern const char nv_rc_file[] __asm__("s_082a6a64");
#include "au_clock_class.h"

struct INvProfiler {
    virtual int Create(const char *name, int *id);
    virtual int Destroy(int id);
    virtual int SetCount(int id, int n);
    virtual int SetName(int id, int i, const char *name);
    virtual int Enable(int id, int on);
};

INvProfiler *nv_profiler() __asm__("FUN_080bde80");

struct gt_avsync;

struct CNvAvSyncNVTI : CNvAvSyncBase {
    char m_dc[0xf0 - 0xe0];
    void *m_res;
    gt_avsync *m_sync;
    INvProfiler *m_prof;
    int m_id;
    int m_x100;
    long long m_x104;
    long long m_x10c;
    long long m_x114;
    double m_x11c;
    virtual void n0();
    CNvAvSyncNVTI();
};

static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

extern const char s_avsync[] __asm__("s_082b75d4");
extern const char s_wait[] __asm__("s_082b75dc");
extern const char s_attach[] __asm__("s_082b75ec");
extern const char s_detach[] __asm__("s_082b75f4");
extern const char s_start[] __asm__("s_082b75fc");
extern const char s_set_speed[] __asm__("s_082b7604");
extern const char s_get_speed[] __asm__("s_082b7610");
extern const char s_set_clock[] __asm__("s_082b761c");
extern const char s_get_clock[] __asm__("s_082b7628");
extern const char s_abort[] __asm__("s_082b7634");

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV13CNvAvSyncNVTI, 0x082b7308");
__asm__(".set _ZTT13CNvAvSyncNVTI, 0x082b743c");
__asm__(".set _ZN13CNvAvSyncBaseC2Ev, FUN_080b0ac0");
__asm__(".set _ZN13CNvAvSyncBaseD2Ev, FUN_080b1840");
__asm__(".global FUN_08178a40\n.set FUN_08178a40, _ZN13CNvAvSyncNVTIC2Ev");
__asm__(".global FUN_08178cc0\n.set FUN_08178cc0, _ZN13CNvAvSyncNVTIC1Ev");

CNvAvSyncNVTI::CNvAvSyncNVTI()
    : m_res(0), m_sync(0), m_prof(nv_profiler()), m_id(-1), m_x100(0), m_x104(0), m_x10c(0), m_x114(0), m_x11c(0)
{
    if (m_prof) {
        if (NV_SUCCEEDED(m_prof->Create(s_avsync, &m_id))) {
            m_prof->SetCount(m_id, 9);
            m_prof->SetName(m_id, 0, s_wait);
            m_prof->SetName(m_id, 1, s_attach);
            m_prof->SetName(m_id, 2, s_detach);
            m_prof->SetName(m_id, 3, s_start);
            m_prof->SetName(m_id, 4, s_set_speed);
            m_prof->SetName(m_id, 5, s_get_speed);
            m_prof->SetName(m_id, 6, s_set_clock);
            m_prof->SetName(m_id, 7, s_get_clock);
            m_prof->SetName(m_id, 8, s_abort);
            m_prof->Enable(m_id, 0);
        }
    }
}
