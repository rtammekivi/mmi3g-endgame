/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZThn116_N29CEngineeringAccessPresCtrlSds12processEventERK32CDiagnoseSpeechNotificationEvent=0x08935d20 */
#include "CEngineeringAccessPresCtrlSds.h"

extern const CHBTraceInfo traceSysKeyToEngKey __asm__("d_09d0470c");
extern const CHBTraceInfo traceProcessSpeechEvent __asm__("d_09d04718");
extern const char sSiskey[] __asm__("s_096d9908");
extern const char sUpdIdResponseStartMonitoringError[] __asm__("s_096d9918");
extern const char sUpdIdResponseStopMonitoringError[] __asm__("s_096d9944");
extern const char sNotInTheSwitch[] __asm__("s_096d996c");

class CDiagnoseSpeechNotificationEvent : public CEngineeringNotificationEvent {
};

EngKey sysKeyToEngKey(CEngineeringAccessPresCtrlSds *self, EngKey sysKey) __asm__("FUN_08935bc8");

EngKey sysKeyToEngKey(CEngineeringAccessPresCtrlSds *self, EngKey sysKey)
{
    CHBTrace trace(&traceSysKeyToEngKey);
    trace.info(sSiskey, sysKey);
    switch (sysKey) {
    case 0x2042d:
        return 0xd0001;
    case 0x2042e:
        return 0xd0002;
    case 0x2042f:
        return 0xd0003;
    case 0x20430:
        return 0xd0004;
    case 0x20431:
        return 0xd0005;
    case 0x20434:
        return 0xd0008;
    case 0x20439:
        return 0xd000c;
    case 0x2042c:
        return 0xd0000;
    case 0x20433:
        return 0xd0007;
    case 0x20435:
        return 0xd0009;
    case 0x20437:
        return 0xd000a;
    case 0x20438:
        return 0xd000b;
    default:
        return -1;
    }
}

void CEngineeringAccessPresCtrlSds::processEvent(const CDiagnoseSpeechNotificationEvent &event)
{
    CHBTrace trace(&traceProcessSpeechEvent);
    switch (event.m_id) {
    case 0x80000001:
        if (trace.isEnabled(64))
            trace.debug(sUpdIdResponseStartMonitoringError, mDiagnoseSpeechProxyPtr->m_monitoringError);
        break;
    case 0x80000002:
        if (trace.isEnabled(64))
            trace.debug(sUpdIdResponseStopMonitoringError, mDiagnoseSpeechProxyPtr->m_monitoringError);
        break;
    default:
        trace.warning(sNotInTheSwitch);
        break;
    }
}
