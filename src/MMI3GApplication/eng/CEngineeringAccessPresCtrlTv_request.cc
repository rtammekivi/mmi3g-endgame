/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccessPresCtrlTv.h"

extern const CHBTraceInfo traceRequestWriteInt __asm__("d_09d04b5c");
extern const char sRequestWriteIntKeyValue[] __asm__("s_096e1584");
extern const char sRequestWriteIntInterfaceForChannelSetIsNot[] __asm__("s_096e15c8");
extern const char sRequestWriteIntInterfaceForVThresholdTvActual[] __asm__("s_096e1624");
extern const char sRequestWriteIntInterfaceForVThresholdTvStored[] __asm__("s_096e168c");

void CEngineeringAccessPresCtrlTv::requestWriteInt(const EngKey &key, const int &value)
{
    CHBTrace trace(&traceRequestWriteInt);
    trace.info(sRequestWriteIntKeyValue, key, value);
    switch (key) {
    case 0x4000b:
        trace.info(sRequestWriteIntInterfaceForChannelSetIsNot);
        m_listener->responseWriteInt(1, key, 4);
        break;
    case 0x4000c:
        trace.info(sRequestWriteIntInterfaceForVThresholdTvActual);
        m_listener->responseWriteInt(1, key, 4);
        break;
    case 0x4000d:
        trace.info(sRequestWriteIntInterfaceForVThresholdTvStored);
        m_listener->responseWriteInt(1, key, 4);
        break;
    default:
        m_listener->responseWriteInt(1, key, ENG_INVALID_KEY);
        break;
    }
}
