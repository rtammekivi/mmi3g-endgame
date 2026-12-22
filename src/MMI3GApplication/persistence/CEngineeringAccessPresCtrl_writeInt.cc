/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiRequestWriteInt __asm__("d_09d0323c");
extern const char sWriteInt[] __asm__("s_096b9e60");
extern const char *unknownKeyText __asm__("d_09a5032c");
extern const char writeIntRequest __asm__("d_09a50329");

void CEngineeringAccessPresCtrl::requestWriteInt(const long long &key, const int &value)
{
    CHBTrace trace(&tiRequestWriteInt);
    trace.info(sWriteInt, key, value);
    if (key >> 16 == 0x7fff) {
        ppcManagement(key, writeIntRequest);
    } else {
        CEngineeringAccess *target = access(key >> 16);
        if (target) {
            target->requestWriteInt(key, value);
        } else {
            trace.warning(unknownKeyText);
            m_stub->responseWriteInt(1, key, 2);
        }
    }
}
