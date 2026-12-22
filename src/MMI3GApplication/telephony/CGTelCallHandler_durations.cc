/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CTelCallInfoC1Ev=0x08f7de78 _ZN12CTelCallInfoC1ERKS_=0x08f7df10 _ZN12CTelCallInfoD1Ev=0x08f7dea8 _ZN19CNameResolveRequestC1Ev=0x08f7e2e8 _ZN19CNameResolveRequestD1Ev=0x08f7e2a8 */
#include "CGTelCallHandler.h"

extern const char msgActiveCallDuration[] __asm__("s_0950aa04");
extern const char msgOnHoldCallDuration[] __asm__("s_0950aa34");

void CGTelCallHandler::handleCallDuration()
{
    unsigned char i = 0;
    unsigned char count = m_phone->callDuration()->count();
    m_durations.resize(0);
    for (; i < count; i++) {
        CCallDurationProperty *duration = m_phone->callDuration();
        m_durations.append((unsigned short)duration->getDuration(&duration->m_durations, i));
    }
    resizeCallInfos();
    updateDurations();
}

void CGTelCallHandler::updateDurations()
{
    CHBTrace trace(&traceTelCallHandler);
    if (m_stub->m_activeCallsStatus != ATTRIBUTE_VALID) {
        hbAssertFailed(1211, sourceFileTelCallHandler);
    } else {
        m_activeDurations->resize(0);
        for (unsigned char i = 0; i < m_activeCalls->count(); i++) {
            if ((*m_activeCalls)[i].m_callId >= m_durations.count()) {
                hbAssertFailed(1218, sourceFileTelCallHandler);
            } else {
                const unsigned &duration = m_durations[(*m_activeCalls)[i].m_callId];
                trace.info(msgActiveCallDuration, (*m_activeCalls)[i].m_callId, duration);
                const unsigned &value = m_durations[(*m_activeCalls)[i].m_callId];
                m_activeDurations->append(value);
            }
        }
        m_stub->notifyAttribute(ATTRIBUTE_ACTIVE_DURATIONS);
    }
    if (m_stub->m_onHoldCallsStatus != ATTRIBUTE_VALID) {
        hbAssertFailed(1227, sourceFileTelCallHandler);
    } else {
        m_onHoldDurations->resize(0);
        for (unsigned char i = 0; i < m_onHoldCalls->count(); i++) {
            if ((*m_onHoldCalls)[i].m_callId >= m_durations.count()) {
                hbAssertFailed(1235, sourceFileTelCallHandler);
            } else {
                const unsigned &duration = m_durations[(*m_onHoldCalls)[i].m_callId];
                trace.info(msgOnHoldCallDuration, (*m_onHoldCalls)[i].m_callId, duration);
                const unsigned &value = m_durations[(*m_onHoldCalls)[i].m_callId];
                m_onHoldDurations->append(value);
            }
        }
        m_stub->notifyAttribute(ATTRIBUTE_ON_HOLD_DURATIONS);
    }
}
