/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const char *unknownKeyText __asm__("d_09a50360");
extern const CHBTraceInfo tiDabWriteString __asm__("d_09d04540");
extern const char sWriteString[] __asm__("s_096d5984");

void CEngineeringAccessDab::requestWriteString(const long long &key, const CHBString &text)
{
    CHBTrace trace(&tiDabWriteString);
    m_result = 0;
    if (m_tuner) {
        switch (key) {
        case 0x110026:
        case 0x11002e:
            m_tuner->requestSeek(2);
            break;
        case 0x110029:
        case 0x11002f:
            m_tuner->requestSeek(1);
            break;
        case 0x110015:
            m_tuner->setMonitoring(1);
            break;
        case 0x110016:
            m_tuner->setMonitoring(0);
            break;
        default:
            trace.warning(sWriteString, unknownKeyText);
            m_result = 2;
            break;
        }
    } else {
        m_result = 6;
    }
    if (m_result != 0)
        m_stub->responseWriteString(1, key, m_result);
}
