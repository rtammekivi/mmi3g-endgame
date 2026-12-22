/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccessPresCtrlTmc.h"

extern const CHBTraceInfo traceRequestWriteInt __asm__("d_09d049b4");
extern const CHBTraceInfo traceRequestReadInt __asm__("d_09d049a8");
extern const char sRequestWriteIntKeyValue[] __asm__("s_096dd36c");
extern const char sRequestWriteInt[] __asm__("s_096dd394");
extern const char sRequestReadIntKey[] __asm__("s_096dd3b4");
extern const char sEngineeringModeIs[] __asm__("s_096dd3d0");
extern const char sRequestReadInt[] __asm__("s_096dd3e8");

extern const char *sTmcClassName __asm__("d_09a503b0");
extern const char *sUnhandledKey __asm__("d_09a503ac");

void CEngineeringAccessPresCtrlTmc::requestWriteInt(const EngKey &key, const int &value)
{
    CHBTrace trace(&traceRequestWriteInt);
    trace.info(sRequestWriteIntKeyValue, sTmcClassName, key, value);
    switch (key) {
    case 0x80006:
        requestEngineeringMode(value != 0);
        break;
    default:
        trace.warning(sRequestWriteInt, sTmcClassName, sUnhandledKey);
        m_listener->responseWriteInt(1, key, ENG_INVALID_KEY);
        break;
    }
}

void CEngineeringAccessPresCtrlTmc::requestReadInt(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadInt);
    trace.info(sRequestReadIntKey, sTmcClassName, key);
    int value = 0;
    m_status = ENG_OK;
    switch (key) {
    case 0x80008:
        value = mSGTmcCmdCtrlProxyPtr->getTunerState(m_60);
        break;
    case 0x80002:
        value = mSPHTmcProxyPtr->getMessageCount(m_60);
        break;
    case 0x80001:
        value = mSPHTmcProxyPtr->getReceptionState(m_60);
        break;
    case 0x80006:
        value = mSPHTmcProxyPtr->getEngineeringMode(m_60);
        trace.info(sEngineeringModeIs, value);
        break;
    case 0x80005:
        break;
    default:
        trace.warning(sRequestReadInt, sTmcClassName, sUnhandledKey);
        m_status = ENG_INVALID_KEY;
        break;
    }
    m_listener->responseReadInt(1, key, value, m_status);
}
