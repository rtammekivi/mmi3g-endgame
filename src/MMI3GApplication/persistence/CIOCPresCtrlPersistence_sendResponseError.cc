/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo tiSendResponseError __asm__("d_09d039e8");
extern const char sMethodType[] __asm__("s_096c4bd0");
extern const char sError[] __asm__("s_096c4c1c");

void CIOCPresCtrlPersistence::sendResponseError(int result)
{
    CHBTrace trace(&tiSendResponseError);
    trace.warning(sMethodType, m_operation, m_key);
    switch (m_operation) {
    case 1:
        m_stub->responseReadInt(3, m_key, 0x7fffffff, result);
        break;
    case 2:
        m_stub->responseWriteInt(3, m_key, result);
        break;
    case 3:
        m_stub->responseReadString(3, m_key, CHBString(sError), result);
        break;
    case 4:
        m_stub->responseWriteString(3, m_key, result);
        break;
    case 5: {
        CPersistenceData empty;
        m_stub->responseReadBuffer(3, m_key, empty, result);
        break;
    }
    case 6:
        m_stub->responseWriteBuffer(3, m_key, result);
        break;
    }
}
