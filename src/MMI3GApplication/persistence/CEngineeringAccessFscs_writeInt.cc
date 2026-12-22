/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiFscsWriteInt __asm__("d_09d042f4");
extern const char sWriteInt[] __asm__("s_096cfa7c");
extern const char sInvalidKey[] __asm__("s_096cfab8");

void CEngineeringAccessFscs::requestWriteInt(const long long &key, const int &value)
{
    CHBTrace trace(&tiFscsWriteInt);
    trace.info(sWriteInt, key);
    m_result = 4;
    switch (key) {
    case 0x1c0003:
        m_index = value;
        m_result = 0;
        break;
    case 0x1c0006:
        m_client->resetHistory();
        m_result = 0;
        break;
    default:
        trace.info(sInvalidKey);
        m_result = 2;
        break;
    }
    m_stub->responseWriteInt(1, key, m_result);
}
