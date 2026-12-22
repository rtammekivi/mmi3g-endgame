/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiRequestWriteString __asm__("d_09d0320c");
extern const char sWriteString[] __asm__("s_096b9dac");
extern const char *unknownKeyText __asm__("d_09a5032c");
extern const char writeStringRequest __asm__("d_09a50328");

void CEngineeringAccessPresCtrl::requestWriteString(const long long &key, const CHBString &text)
{
    CHBTrace trace(&tiRequestWriteString);
    trace.info(sWriteString, key);
    if (key >> 16 == 0x7fff) {
        ppcManagement(key, writeStringRequest);
    } else {
        CEngineeringAccess *target = access(key >> 16);
        if (target) {
            target->requestWriteString(key, text);
        } else {
            trace.warning(unknownKeyText);
            m_stub->responseWriteString(1, key, 2);
        }
    }
}
