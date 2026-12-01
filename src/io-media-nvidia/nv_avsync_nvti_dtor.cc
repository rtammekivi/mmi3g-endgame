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
};

struct gt_avsync {
    void *ctx;
    void *clock;
    ~gt_avsync();
};

int nv_res_free(void *p) __asm__("FUN_08143700");

struct CNvAvSyncNVTI : CNvAvSyncBase {
    char m_dc[0xf0 - 0xe0];
    void *m_res;
    gt_avsync *m_sync;
    INvProfiler *m_prof;
    int m_id;
    virtual void n0();
    ~CNvAvSyncNVTI();
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV13CNvAvSyncNVTI, 0x082b7308");
__asm__(".set _ZTT13CNvAvSyncNVTI, 0x082b743c");
__asm__(".set _ZN9gt_avsyncD1Ev, FUN_082260a0");
__asm__(".set _ZN13CNvAvSyncBaseD2Ev, FUN_080b1840");
__asm__(".global FUN_08179280\n.set FUN_08179280, _ZN13CNvAvSyncNVTID2Ev");
__asm__(".global FUN_08179420\n.set FUN_08179420, _ZN13CNvAvSyncNVTID1Ev");
__asm__(".global FUN_081795c0\n.set FUN_081795c0, _ZN13CNvAvSyncNVTID0Ev");

CNvAvSyncNVTI::~CNvAvSyncNVTI()
{
    if (m_sync) {
        delete m_sync;
        m_sync = 0;
    }
    if (m_res) {
        nv_res_free(m_res);
        m_res = 0;
    }
    if (m_prof && m_id != -1) {
        m_prof->Destroy(m_id);
        m_id = -1;
    }
}
