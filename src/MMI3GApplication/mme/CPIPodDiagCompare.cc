/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceDiagCompare __asm__("d_09ce1f70");
extern const char msgDiagCompareA[] __asm__("s_09595028");
extern const char msgDiagCompareB[] __asm__("s_09595040");
extern const char msgDiagCompareC[] __asm__("s_09595050");
extern const char msgDiagCompareD[] __asm__("s_09595064");

int diagMemcmp(const void *a, const void *b, unsigned n) __asm__("FUN_0804a72c");

struct CPIPodDiagCompare {
    int compare() __asm__("FUN_085e5fb0");

    char m_pad0[44];
    const char *m_44;
    CHBString m_48;
};

int CPIPodDiagCompare::compare()
{
    CHBTrace trace(&traceDiagCompare);
    trace.info(msgDiagCompareA);
    if (m_44) {
        trace.info(msgDiagCompareB);
        trace.info(msgDiagCompareC, m_48.c_str());
        int r = diagMemcmp(m_44, m_48.c_str(), m_48.length());
        trace.info(msgDiagCompareD, r);
    }
    return 1000;
}
