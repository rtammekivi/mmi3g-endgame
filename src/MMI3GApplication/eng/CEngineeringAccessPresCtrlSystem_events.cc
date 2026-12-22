/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZThn100_N32CEngineeringAccessPresCtrlSystem12processEventERK25CSGOnOffNotificationEvent=0x08943268 _ZThn164_N32CEngineeringAccessPresCtrlSystem12processEventERK31CSPSwdlDevCtrlNotificationEvent=0x089435a4 */
#include "CEngineeringAccessPresCtrlSystem.h"

extern const CHBTraceInfo traceProcessOnOffEvent __asm__("d_09d04af0");
extern const char sUnknown[] __asm__("s_096e060c");
extern const char sLightOnEvent[] __asm__("s_096e0614");
extern const char sHardwareEvent[] __asm__("s_096e0624");
extern const char sInternalEvent[] __asm__("s_096e0634");
extern const char sUndefinedReason[] __asm__("s_096e0644");
extern const char sProccessEventGotEventWithUpdIdResponsesetMMIState[] __asm__("s_096e0658");
extern const char sGotAnUnexpectedEvent[] __asm__("s_096e06b4");

class CSGOnOffNotificationEvent : public CEngineeringNotificationEvent {
};

class CSPSwdlDevCtrlNotificationEvent : public CEngineeringNotificationEvent {
};

enum EWakeupReason {
    WAKEUP_UNKNOWN,
    WAKEUP_LIGHT_ON,
    WAKEUP_HARDWARE,
    WAKEUP_INTERNAL
};

void wakeupReasonToString(CEngineeringAccessPresCtrlSystem *self, const EWakeupReason &reason, CHBString &name) __asm__("FUN_08943198");

void wakeupReasonToString(CEngineeringAccessPresCtrlSystem *self, const EWakeupReason &reason, CHBString &name)
{
    switch (reason) {
    case WAKEUP_UNKNOWN:
        name = sUnknown;
        break;
    case WAKEUP_LIGHT_ON:
        name = sLightOnEvent;
        break;
    case WAKEUP_HARDWARE:
        name = sHardwareEvent;
        break;
    case WAKEUP_INTERNAL:
        name = sInternalEvent;
        break;
    default:
        name = sUndefinedReason;
        break;
    }
}

void CEngineeringAccessPresCtrlSystem::processEvent(const CSGOnOffNotificationEvent &event)
{
    CHBTrace trace(&traceProcessOnOffEvent);
    switch (event.m_id) {
    case 0xc0000005:
        trace.info(sProccessEventGotEventWithUpdIdResponsesetMMIState);
        m_listener->responseWriteInt(1, 0x50005, ENG_OK);
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(sGotAnUnexpectedEvent, event.m_id);
        break;
    }
}

void CEngineeringAccessPresCtrlSystem::processEvent(const CSPSwdlDevCtrlNotificationEvent &event)
{
    if (event.m_id == 8 && m_280 == 1) {
        m_60 = mSPSwdlDevCtrlProxyPtr->m_248;
        if (m_60 == 2)
            m_listener->responseWriteInt(1, 0x5002d, ENG_OK);
        else
            m_listener->responseWriteInt(1, 0x5002d, ENG_TRANSACTION_FAILED);
        m_280 = 0;
    }
}
