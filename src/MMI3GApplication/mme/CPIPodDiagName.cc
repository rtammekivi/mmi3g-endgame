/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceDiagName __asm__("d_09ce1f48");
extern const char msgDiagName[] __asm__("s_09594a70");

struct CPIPodDiagNameHolder {
    CHBString copy() const __asm__("FUN_085e4f48");

    CHBString m_name;
};

CHBString CPIPodDiagNameHolder::copy() const
{
    return m_name;
}

struct CPIPodDiagNameSrc {
    char m_pad0[20];
    CPIPodDiagNameHolder m_holder;
};

struct CPIPodDiagNameSub {
    int m_0;
    CHBString m_name;
    char m_pad8[8];
    int m_flag;
    char m_pad20[8];
    int m_28;
    int m_32;
};

struct CPIPodDiagNameDst {
    void check(const CPIPodDiagNameSrc *src) __asm__("FUN_085e51bc");

    char m_pad0[0xbc];
    CPIPodDiagNameSub m_sub;
};

void CPIPodDiagNameDst::check(const CPIPodDiagNameSrc *src)
{
    CHBTrace trace(&traceDiagName);
    trace.info(msgDiagName, m_sub.m_28, m_sub.m_32);
    if (src->m_holder.copy() == m_sub.m_name)
        m_sub.m_flag = 1;
}
