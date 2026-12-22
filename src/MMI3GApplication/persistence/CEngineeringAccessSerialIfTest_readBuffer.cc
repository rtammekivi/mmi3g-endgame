/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiSerialReadBuffer __asm__("d_09d04318");
extern const char sReadBuffer[] __asm__("s_096d0608");
extern const char sInvalidKey[] __asm__("s_096d064c");

void CEngineeringAccessSerialIfTest::requestReadBuffer(const long long &key)
{
    CHBTrace trace(&tiSerialReadBuffer);
    trace.info(sReadBuffer, key);
    CPersistenceData data;
    switch (key) {
    case 0x1a0002:
        m_etc->requestResult(this);
        break;
    case 0x1a0007:
        m_vics->requestResult(this);
        break;
    case 0x1a000b:
        m_ipod->requestResult(this);
        break;
    default:
        trace.info(sInvalidKey);
        m_stub->responseReadBuffer(1, key, data, 2);
        break;
    }
}
