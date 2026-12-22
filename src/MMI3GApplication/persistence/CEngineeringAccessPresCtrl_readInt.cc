/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiRequestReadInt __asm__("d_09d03230");
extern const char sReadInt[] __asm__("s_096b9e24");
extern const char *unknownKeyText __asm__("d_09a5032c");

void CEngineeringAccessPresCtrl::requestReadInt(const long long &key)
{
    CHBTrace trace(&tiRequestReadInt);
    trace.info(sReadInt, key);
    if (key >> 16 == 0x7fff) {
        m_stub->responseReadInt(1, key, 0, 0);
    } else {
        CEngineeringAccess *target = access(key >> 16);
        if (target) {
            target->requestReadInt(key);
        } else {
            trace.warning(unknownKeyText);
            m_stub->responseReadInt(1, key, 0, 2);
        }
    }
}
