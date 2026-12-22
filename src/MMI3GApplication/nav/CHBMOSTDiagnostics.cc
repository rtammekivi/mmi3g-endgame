/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN24CHBUnacknowledgedMessageC1Ev=0x08deb600 _ZN24CHBUnacknowledgedMessageD1Ev=0x08deb664 _ZN20CHBUnansweredMessageC1Ev=0x08deb6d6 _ZN20CHBUnansweredMessageD1Ev=0x08deb74a _ZN20CHBMostErrorCountersC1Ev=0x08deb7c6 _ZN20CHBMostErrorCountersD1Ev=0x08deb810 */
#include "CHBMOSTDiagnostics.h"

extern const CHBTraceInfo traceDiagnostics __asm__("d_09d0fca8");
extern const char s_file[] __asm__("s_09853034");
extern const char s_shortUnlockEvent[] __asm__("s_0985304c");
extern const char s_dumpAll[] __asm__("s_09853080");
extern const char s_dumpShortUnlock[] __asm__("s_098530a0");
extern const char s_dumpCriticalUnlock[] __asm__("s_098530b4");
extern const char s_dumpLightNotOff[] __asm__("s_098530c8");
extern const char s_dumpConfigStatus[] __asm__("s_098530dc");
extern const char s_dumpSuddenLightOff[] __asm__("s_098530f0");
extern const char s_dumpUnacknowledged[] __asm__("s_09853104");
extern const char s_dumpUnanswered[] __asm__("s_09853140");
extern const char s_mprChangedDelayed[] __asm__("s_0985317c");
extern const char s_netOnEvent[] __asm__("s_098531e4");
extern const char s_netOnUnexpected[] __asm__("s_09853210");
extern const char s_netOffEvent[] __asm__("s_09853268");
extern const char s_criticalUnlockEvent[] __asm__("s_09853294");
extern const char s_configurationStatus[] __asm__("s_098532f8");
extern const char s_deviceNoAnswer[] __asm__("s_09853360");
extern const char s_netOnTimeStatus[] __asm__("s_098533c8");
extern const char s_resetErrorCounters[] __asm__("s_098533fc");
extern const char s_timerEvent[] __asm__("s_09853430");
extern const char s_timerShortUnlock[] __asm__("s_09853464");
extern const char s_timerLightNotOff[] __asm__("s_098534b4");
extern const char s_timerConfigStatus[] __asm__("s_0985351c");
extern const char s_timerUnknown[] __asm__("s_0985358c");

CHBUnacknowledgedMessage::CHBUnacknowledgedMessage()
    : count(0), deviceId(0), fblockId(0), instanceId(0), functionId(0), opType(0)
{
}

int CHBUnacknowledgedMessage::operator==(const CHBUnacknowledgedMessage &other) const
{
    int isEqual = 1;
    if (this != &other) {
        isEqual = count == other.count;
        if (isEqual)
            isEqual = deviceId == other.deviceId;
        if (isEqual)
            isEqual = fblockId == other.fblockId;
        if (isEqual)
            isEqual = instanceId == other.instanceId;
        if (isEqual)
            isEqual = functionId == other.functionId;
        if (isEqual)
            isEqual = opType == other.opType;
    }
    return isEqual;
}

CHBUnansweredMessage::CHBUnansweredMessage()
    : count(0), deviceId(0), fblockId(0), instanceId(0), functionId(0), opType(0)
{
}

int CHBUnansweredMessage::operator==(const CHBUnansweredMessage &other) const
{
    int isEqual = 1;
    if (this != &other) {
        isEqual = count == other.count;
        if (isEqual)
            isEqual = deviceId == other.deviceId;
        if (isEqual)
            isEqual = fblockId == other.fblockId;
        if (isEqual)
            isEqual = instanceId == other.instanceId;
        if (isEqual)
            isEqual = functionId == other.functionId;
        if (isEqual)
            isEqual = opType == other.opType;
    }
    return isEqual;
}

void CHBMOSTDiagnostics::reportShortUnlockEvent()
{
    CHBTrace trace(&traceDiagnostics);
    trace.info(s_shortUnlockEvent, m_shortUnlocks);
    if (m_unlockState == UNLOCK_READY || m_unlockState == UNLOCK_DETECTED) {
        m_shortUnlockTimer.start(100, 1);
        m_unlockState = UNLOCK_DETECTED;
    }
}

void CHBMOSTDiagnostics::dumpAll()
{
    CHBTrace trace(&traceDiagnostics);
    trace.info(s_dumpAll);
    trace.info(s_dumpShortUnlock, m_shortUnlocks);
    trace.info(s_dumpCriticalUnlock, m_criticalUnlocks);
    trace.info(s_dumpLightNotOff, m_lightNotOff);
    trace.info(s_dumpConfigStatus, m_configStatusTimeouts);
    trace.info(s_dumpSuddenLightOff, m_suddenLightOffs);
    trace.info(s_dumpUnacknowledged, m_unacknowledged.count, m_unacknowledged.deviceId, m_unacknowledged.fblockId,
               m_unacknowledged.instanceId, m_unacknowledged.functionId, m_unacknowledged.opType);
    trace.info(s_dumpUnanswered, m_unanswered.count, m_unanswered.deviceId, m_unanswered.fblockId,
               m_unanswered.instanceId, m_unanswered.functionId, m_unanswered.opType);
}

void CHBMOSTDiagnostics::reportMPRChangedDelayedEvent(int oldPosition, int newPosition)
{
    CHBTrace trace(&traceDiagnostics);
    trace.info(s_mprChangedDelayed);
    if (m_unlockState == UNLOCK_POSITION_CHANGED) {
        if (oldPosition == newPosition && !m_isShutdown) {
            m_shortUnlocks++;
            updateShortUnlock(m_shortUnlocks);
            dumpAll();
        }
        m_unlockState = UNLOCK_READY;
    }
}

void CHBMOSTDiagnostics::reportNetOnEvent()
{
    CHBTrace trace(&traceDiagnostics);
    trace.info(s_netOnEvent);
    updateNetOff(0);
    m_netOnTimer.start(10000, 1);
    if (m_unlockState == UNLOCK_IDLE)
        m_unlockState = UNLOCK_NET_ON;
    else
        trace.warning(s_netOnUnexpected, m_unlockState);
    if (m_configStatus == 0) {
        m_configStatusTimer.start(15000, 1);
        if (!m_netService)
            hbAssertFailed(142, s_file);
        else
            m_netService->startLightDetection();
    }
}

void CHBMOSTDiagnostics::reportNetOffEvent()
{
    CHBTrace trace(&traceDiagnostics);
    trace.info(s_netOffEvent);
    int wasNetOff = isNetOff();
    updateNetOff(1);
    if (!wasNetOff) {
        if (!m_isShutdown) {
            if (!m_hasCriticalUnlock) {
                m_suddenLightOffs++;
                updateSuddenLightOff(m_suddenLightOffs);
                dumpAll();
            } else {
                m_hasCriticalUnlock = 0;
            }
        } else {
            m_lightOffTimer.stop();
            m_isShutdown = 0;
        }
        m_netOnTimer.stop();
        m_unlockState = UNLOCK_IDLE;
        m_configStatusTimer.stop();
        m_shortUnlockTimer.stop();
    }
}

void CHBMOSTDiagnostics::reportCriticalUnlockEvent()
{
    CHBTrace trace(&traceDiagnostics);
    trace.info(s_criticalUnlockEvent);
    m_hasCriticalUnlock = 1;
    if (!m_isShutdown) {
        m_criticalUnlocks++;
        updateCriticalUnlock(m_criticalUnlocks);
        dumpAll();
    }
}

void CHBMOSTDiagnostics::reportConfigurationStatus(int status)
{
    CHBTrace trace(&traceDiagnostics);
    trace.info(s_configurationStatus, status);
    switch (status) {
    case 1:
    case 2:
    case 3:
        if (m_unlockState == UNLOCK_NET_ON_STABLE)
            m_unlockState = UNLOCK_READY;
        else if (m_unlockState == UNLOCK_NET_ON)
            m_unlockState = UNLOCK_CONFIGURED;
        break;
    }
    m_configStatus = status;
    m_configStatusTimer.stop();
}

void CHBMOSTDiagnostics::reportDeviceNoAnswer(unsigned short deviceId, unsigned char fblockId,
                                              unsigned char instanceId, unsigned short functionId,
                                              unsigned char opType)
{
    CHBTrace trace(&traceDiagnostics);
    trace.info(s_deviceNoAnswer);
    m_unanswered.count++;
    m_unanswered.deviceId = deviceId;
    m_unanswered.fblockId = fblockId;
    m_unanswered.instanceId = instanceId;
    m_unanswered.functionId = functionId;
    m_unanswered.opType = opType;
    updateUnansweredMessage(m_unanswered);
    dumpAll();
}

void CHBMOSTDiagnostics::reportNetOnTimeStatus(int info)
{
    CHBTrace trace(&traceDiagnostics);
    trace.info(s_netOnTimeStatus, info);
    if (info != 0) {
        if (info != 15000) {
            if (m_configStatusTimer.isActive() == 1)
                m_configStatusTimer.stop();
            m_configStatusTimer.start(15000 - info, 1);
        }
        if (info != 10000) {
            if (m_netOnTimer.isActive() == 1)
                m_netOnTimer.stop();
            m_netOnTimer.start(10000 - info, 1);
        }
    }
}

void CHBMOSTDiagnostics::requestSetTxGain(const int &gain)
{
    if (!m_netService) {
        hbAssertFailed(334, s_file);
    } else {
        switch (gain) {
        case 1:
            m_netService->setTxGain(1);
            break;
        case 0:
            m_netService->setTxGain(0);
            break;
        }
    }
}

void CHBMOSTDiagnostics::requestResetErrorCounters()
{
    CHBTrace trace(&traceDiagnostics);
    trace.info(s_resetErrorCounters);
    m_shortUnlocks = 0;
    m_criticalUnlocks = 0;
    m_lightNotOff = 0;
    m_configStatusTimeouts = 0;
    m_suddenLightOffs = 0;
    m_unacknowledged = CHBUnacknowledgedMessage();
    m_unanswered = CHBUnansweredMessage();
    updateShortUnlock(m_shortUnlocks);
    updateCriticalUnlock(m_criticalUnlocks);
    updateLightNotOff(m_lightNotOff);
    updateConfigStatusTimeout(m_configStatusTimeouts);
    updateUnacknowledgedMessage(m_unacknowledged);
    updateUnansweredMessage(m_unanswered);
    updateSuddenLightOff(m_suddenLightOffs);
    dumpAll();
}

void CHBMOSTDiagnostics::requestErrorCounters()
{
    CHBMostErrorCounters result;
    unsigned char data[17];
    for (int i = 0; i < 17; i++)
        data[i] = 0;
    if (!m_netService)
        hbAssertFailed(390, s_file);
    else
        m_netService->readErrorCounters(data);
    result.version = data[0];
    result.counters[0] = data[1] << 16 | data[2] << 8 | data[3];
    result.counters[1] = data[4] << 16 | data[5] << 8 | data[6];
    result.counters[2] = data[7] << 24 | data[8] << 16 | data[9] << 8 | data[10];
    result.counters[3] = data[11] << 16 | data[12] << 8 | data[13];
    result.counters[4] = data[14] << 16 | data[15] << 8 | data[16];
    responseErrorCounters(result);
}

void CHBMOSTDiagnostics::processEvent(CHBTimerEvent &event)
{
    CHBTrace trace(&traceDiagnostics);
    trace.info(s_timerEvent);
    if (CHBFuncTimer::matches(event.m_timerId, &m_netOnTimer)) {
        trace.info(s_timerShortUnlock);
        if (m_unlockState == UNLOCK_CONFIGURED)
            m_unlockState = UNLOCK_READY;
        else if (m_unlockState == UNLOCK_NET_ON)
            m_unlockState = UNLOCK_NET_ON_STABLE;
    } else if (CHBFuncTimer::matches(event.m_timerId, &m_lightOffTimer)) {
        trace.info(s_timerLightNotOff);
        m_lightNotOff++;
        updateLightNotOff(m_lightNotOff);
        dumpAll();
    } else if (CHBFuncTimer::matches(event.m_timerId, &m_configStatusTimer)) {
        trace.info(s_timerConfigStatus);
        m_configStatusTimeouts++;
        updateConfigStatusTimeout(m_configStatusTimeouts);
        dumpAll();
    } else if (CHBFuncTimer::matches(event.m_timerId, &m_shortUnlockTimer)) {
        if (m_unlockState == UNLOCK_DETECTED) {
            if (!m_isShutdown) {
                m_shortUnlocks++;
                updateShortUnlock(m_shortUnlocks);
                dumpAll();
            }
            m_unlockState = UNLOCK_READY;
        }
    } else {
        trace.warning(s_timerUnknown);
    }
}

void CHBMOSTDiagnostics::requestSetExclusiveMode(const int &mode)
{
    m_exclusiveMode = mode;
    if (m_netService)
        m_netService->setExclusiveMessageTransmissionMode(mode);
}
