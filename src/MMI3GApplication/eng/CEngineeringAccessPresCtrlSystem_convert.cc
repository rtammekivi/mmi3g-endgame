/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __movstrSI12_i4=0x0804d180 _ZN13CSystemUptimeC1ERKS_=0x0876cfbc _ZN13CSystemUptimeD1Ev=0x0876cffc _ZThn116_N32CEngineeringAccessPresCtrlSystem12processEventERK26CSPHOnOffNotificationEvent=0x08943384 _ZThn212_N32CEngineeringAccessPresCtrlSystem12processEventERK37CSPHSplashscreenCtrlNotificationEvent=0x08944c90 */
#include "CEngineeringAccessPresCtrlSystem.h"

extern const CHBTraceInfo traceProcessSPHOnOffEvent __asm__("d_09d04ae4");
extern const CHBTraceInfo traceProcessSplashscreenCtrlEvent __asm__("d_09d04acc");
extern const char sGotEventUpdIdCurrentUptimeSystem0xDon[] __asm__("s_096e06d0");
extern const char sGotEventUpdIdCurrentUptimeSystem0xWant[] __asm__("s_096e0710");
extern const char sGotEventUpdIdCurrentUptimeSystem0xWant2[] __asm__("s_096e0754");
extern const char sGotAnUnexpectedEvent[] __asm__("s_096e06b4");
extern const char sProcessEventImplementationForKeyMissingInProcessEvent[] __asm__("s_096e0fe0");
extern const char sProcessEventInvalidCallerDataRequestTypeMustNot[] __asm__("s_096e1050");

void convertSystemState(CEngineeringAccessPresCtrlSystem *self, const int &value, int &result) __asm__("FUN_089430fc");
void convertVariant(CEngineeringAccessPresCtrlSystem *self, const int &value, int &result) __asm__("FUN_08943158");
void uptimeToHours(CEngineeringAccessPresCtrlSystem *self, const unsigned &value, int &result) __asm__("FUN_08943318");
void uptimeToMinutes(CEngineeringAccessPresCtrlSystem *self, const unsigned &value, int &result) __asm__("FUN_08943344");

void convertSystemState(CEngineeringAccessPresCtrlSystem *self, const int &value, int &result)
{
    switch (value) {
    case 1:
        result = 0;
        break;
    case 2:
        result = 1;
        break;
    case 3:
        result = 2;
        break;
    case 4:
        result = 3;
        break;
    case 5:
        result = 4;
        break;
    case 6:
        result = 5;
        break;
    case 7:
        result = 6;
        break;
    case 8:
        result = 7;
        break;
    default:
        result = 0;
        break;
    }
}

void convertVariant(CEngineeringAccessPresCtrlSystem *self, const int &value, int &result)
{
    switch (value) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    default:
        result = 0;
        break;
    }
}

void uptimeToHours(CEngineeringAccessPresCtrlSystem *self, const unsigned &value, int &result)
{
    result = value / 3600000;
    if (result > 99)
        result = 99;
}

void uptimeToMinutes(CEngineeringAccessPresCtrlSystem *self, const unsigned &value, int &result)
{
    result = value % 3600000 / 60000;
}

class CSPHOnOffNotificationEvent : public CEngineeringNotificationEvent {
};

class CSPHSplashscreenCtrlNotificationEvent : public CEngineeringNotificationEvent {
};

void CEngineeringAccessPresCtrlSystem::processEvent(const CSPHOnOffNotificationEvent &event)
{
    CHBTrace trace(&traceProcessSPHOnOffEvent);
    int value = 0;
    EngKey key = 0;
    switch (event.m_id) {
    case 0xc0000001: {
        CSystemUptime uptime(mSPHOnOffProxyPtr->getUptime(m_60));
        if (!((m_uptimeRequests >> UPTIME_HOURS) & 1) && !((m_uptimeRequests >> UPTIME_MINUTES) & 1)) {
            if (trace.isEnabled(64))
                trace.debug(sGotEventUpdIdCurrentUptimeSystem0xDon, event.m_id);
            return;
        }
        if (m_uptimeRequests & (1 << UPTIME_HOURS)) {
            if (trace.isEnabled(64))
                trace.debug(sGotEventUpdIdCurrentUptimeSystem0xWant, event.m_id);
            m_uptimeRequests &= ~(1 << UPTIME_HOURS);
            key = 0x5000a;
            if (m_60 == 2) {
                uptimeToHours(this, uptime.m_minutes, value);
                m_status = ENG_OK;
            } else {
                value = 0;
                m_status = ENG_TRANSACTION_FAILED;
            }
            m_listener->responseReadInt(1, key, value, m_status);
        }
        if (m_uptimeRequests & (1 << UPTIME_MINUTES)) {
            if (trace.isEnabled(64))
                trace.debug(sGotEventUpdIdCurrentUptimeSystem0xWant2, event.m_id);
            m_uptimeRequests &= ~(1 << UPTIME_MINUTES);
            key = 0x5000b;
            if (m_60 == 2) {
                uptimeToMinutes(this, uptime.m_minutes, value);
                m_status = ENG_OK;
            } else {
                value = 0;
                m_status = ENG_TRANSACTION_FAILED;
            }
            m_listener->responseReadInt(1, key, value, m_status);
        }
        break;
    }
    default:
        if (trace.isEnabled(64))
            trace.debug(sGotAnUnexpectedEvent, event.m_id);
        return;
    }
}

void CEngineeringAccessPresCtrlSystem::processEvent(const CSPHSplashscreenCtrlNotificationEvent &event)
{
    CHBTrace trace(&traceProcessSplashscreenCtrlEvent);
    m_event = ((EngKey)event.m_proxy << 32) + event.m_id;
    signed char index;
    switch (event.m_type) {
    case ENG_EVENT_REQUEST_OK:
        switch (event.m_id) {
        case 0x80000000:
            for (;;) {
                index = m_pending.find(m_event);
                if (index == -1)
                    break;
                m_request = m_pending.at(index);
                m_pending.remove(index);
                if (m_request.key == 0x5003e) {
                    m_int = 1;
                    if (m_request.type == ENG_WRITE_INT)
                        m_listener->responseWriteInt(1, m_request.key, ENG_OK);
                    if (m_request.type == ENG_WRITE_STRING)
                        m_listener->responseWriteString(1, m_request.key, ENG_OK);
                } else {
                    trace.error(sProcessEventImplementationForKeyMissingInProcessEvent, m_request.key);
                    abortRequest(m_request, ENG_TRANSACTION_FAILED);
                }
            }
            break;
        }
        break;
    case ENG_EVENT_REQUEST_INVALID:
        abortInvalidRequest(m_event);
        break;
    case ENG_EVENT_ATTRIBUTE_OK:
        for (;;) {
            index = m_pending.find(m_event);
            if (index == -1)
                break;
            m_request = m_pending.at(index);
            m_pending.remove(index);
            switch (m_request.type) {
            case ENG_READ_INT:
                requestReadInt(m_request.key);
                break;
            case ENG_READ_BUFFER:
                requestReadBuffer(m_request.key);
                break;
            case ENG_READ_STRING:
                requestReadString(m_request.key);
                break;
            default:
                trace.error(sProcessEventInvalidCallerDataRequestTypeMustNot, m_request.type);
                break;
            }
        }
        break;
    case ENG_EVENT_ATTRIBUTE_INVALID:
        abortInvalidAttribute(m_event);
        break;
    case ENG_EVENT_BUSY:
        abortBusy(m_event);
        break;
    case ENG_EVENT_ERROR:
    default:
        abortFailed(m_event);
        break;
    }
}
