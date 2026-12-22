/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSDARSTunerPresCtrl.h"

extern const CHBTraceInfo traceDeviceConnected __asm__("d_09d050fc");
extern const CHBTraceInfo traceProcessInfoEvent __asm__("d_09d05168");
extern const CHBTraceInfo traceProcessTimerEvent __asm__("d_09d0515c");
extern const char sListsReceived[] __asm__("s_096e87ec");
extern const char sNo[] __asm__("s_096e7fc8");
extern const char sYes[] __asm__("s_096e7fc4");
extern const char sPersistencyLoaded[] __asm__("s_096e8800");
extern const char sNotificationTime[] __asm__("s_096e8818");
extern const char sNotificationTimerStarted[] __asm__("s_096e8830");
extern const char sNotificationTimerRunning[] __asm__("s_096e8850");
extern const char sImmediatelyStartListNotifications[] __asm__("s_096e8870");
extern const char sStartListNotificationFallbackTimer[] __asm__("s_096e8898");
extern const char sStartListNotificationTimer[] __asm__("s_096e88c0");
extern const char sProcessInfoEventErrorInternal[] __asm__("s_096e8eec");
extern const char sProcessInfoEventStatusTimeout[] __asm__("s_096e8f14");
extern const char sProcessInfoEventMethodTimeout[] __asm__("s_096e8f3c");
extern const char sProcessInfoEventNotificationTimeout[] __asm__("s_096e8f64");
extern const char sProcessTimerEventSelectStationTimeoutNeitherProcessingNorResult[] __asm__("s_096e8f90");
extern const char sProcessTimerEventSelectOperatingModeTimeoutNeitherProcessingNorResult[] __asm__("s_096e8ff8");
extern const char sProcessTimerEventVersionInfoTimeoutNeitherProcessingNorResult[] __asm__("s_096e9068");
extern const char sProcessTimerEventStationListTimeoutEndOfListDetected[] __asm__("s_096e90d0");
extern const char sProcessTimerEventCategoryListTimeoutEndOfListDetected[] __asm__("s_096e911c");
extern const char sTimerExpiredStartListNotifications[] __asm__("s_096e9168");
extern const char sFormat[] __asm__("s_096e7db0");

void CSDARSTunerPresCtrl::processProcessing(const CFBlockInfoEvent &event)
{
    switch (event.m_info.m_functionId) {
    case 3920:
        processProcessingSelectStation();
        break;
    case 4000:
        processProcessingSelectOperatingMode();
        break;
    case 4003:
        processProcessingVersionInfo();
        break;
    }
}

void CSDARSTunerPresCtrl::processError(const CFBlockInfoEvent &event)
{
    switch (event.m_info.m_functionId) {
    case 3920:
        processResultSelectStation(1);
        break;
    case 4000:
        processResultSelectOperatingMode(1);
        break;
    case 4003:
        processResultVersionInfo(1);
        break;
    }
}

void CSDARSTunerPresCtrl::processResult(const CFBlockInfoEvent &event)
{
    switch (event.m_info.m_functionId) {
    case 3920:
        processResultSelectStation(0);
        break;
    case 4000:
        processResultSelectOperatingMode(0);
        break;
    case 4003:
        processResultVersionInfo(0);
        break;
    }
}

void CSDARSTunerPresCtrl::deviceConnected()
{
    CHBTrace trace(&traceDeviceConnected);
    setDeviceState(3);
    m_deviceConnected = 1;
    m_tuner->serviceProvider()->notify(1);
    m_tuner->electronicCode()->notify(1);
    m_tuner->electronicCodeDataModule()->notify(1);
    m_tuner->subscriptionStatus()->refresh();
    m_tuner->currentStationInfo()->refresh();
    m_tuner->radioText()->refresh();
    m_tuner->signalQuality()->refresh();
    updateOperatingMode();
    registerAudioSources();
    trace.info(sListsReceived, m_categoryListReceived == 0 && m_stationListReceived == 0 ? sNo : sYes);
    trace.info(sPersistencyLoaded, m_persistencyLoaded == 0 ? sNo : sYes);
    trace.info(sNotificationTime, m_notificationTime);
    trace.info(sNotificationTimerStarted, notificationTimerStarted == 0 ? sNo : sYes);
    if (trace.isEnabled(64))
        trace.debug(sNotificationTimerRunning, !m_notificationTimer.isRunning() ? sNo : sYes);
    if (m_categoryListReceived == 1 || m_stationListReceived == 1
        || (m_persistencyLoaded == 1 && m_notificationTime == 0)
        || (notificationTimerStarted == 1 && !m_notificationTimer.isRunning())) {
        trace.info(sImmediatelyStartListNotifications);
        startListNotifications();
    } else if (m_persistencyLoaded == 0) {
        trace.info(sStartListNotificationFallbackTimer);
        notificationTimerStarted = 1;
        m_notificationTimer.start(1000, 1);
    } else {
        trace.info(sStartListNotificationTimer, m_notificationTime);
        notificationTimerStarted = 1;
        m_notificationTimer.start(m_notificationTime, 1);
    }
    retuneSelectedStation();
}

void CSDARSTunerPresCtrl::processInfoEvent(const CFBlockInfoEvent &event)
{
    CHBTrace trace(&traceProcessInfoEvent);
    switch (event.m_info.m_type) {
    case 11:
        deviceConnected();
        break;
    case 12:
        deviceDisconnected();
        break;
    case 7:
        processResult(event);
        break;
    case 1:
        processStatus(event);
        break;
    case 6:
        processProcessing(event);
        break;
    case 4:
        processError(event);
        break;
    case 14:
        trace.warning(sProcessInfoEventErrorInternal, event.m_info.m_functionId);
        break;
    case 10:
        trace.warning(sProcessInfoEventStatusTimeout, event.m_info.m_functionId);
        break;
    case 8:
        trace.warning(sProcessInfoEventMethodTimeout, event.m_info.m_functionId);
        break;
    case 9:
        trace.warning(sProcessInfoEventNotificationTimeout, event.m_info.m_functionId);
        break;
    }
}

void CSDARSTunerPresCtrl::processTimerEvent(const CTimerEvent &event)
{
    CHBTrace trace(&traceProcessTimerEvent);
    if (event.m_timer->isSame(m_selectStationTimer)) {
        trace.warning(sProcessTimerEventSelectStationTimeoutNeitherProcessingNorResult, 1000);
        m_selectStationTimer.stop();
        processResultSelectStation(1);
    } else if (event.m_timer->isSame(m_operatingModeTimer)) {
        trace.warning(sProcessTimerEventSelectOperatingModeTimeoutNeitherProcessingNorResult, 1000);
        m_operatingModeTimer.stop();
        processResultSelectOperatingMode(1);
    } else if (event.m_timer->isSame(m_debugTimer)) {
        trace.warning(sProcessTimerEventVersionInfoTimeoutNeitherProcessingNorResult, 1000);
        m_debugTimer.stop();
        processResultVersionInfo(1);
    } else if (event.m_timer->isSame(m_stationListTimer)) {
        trace.info(sProcessTimerEventStationListTimeoutEndOfListDetected);
        endOfStationListDetected();
    } else if (event.m_timer->isSame(m_categoryListTimer)) {
        trace.info(sProcessTimerEventCategoryListTimeoutEndOfListDetected);
        endOfCategoryListDetected();
    } else if (event.m_timer->isSame(m_notificationTimer)) {
        trace.info(sTimerExpiredStartListNotifications);
        m_notificationTimer.stop();
        startListNotifications();
    } else if (event.m_timer->isSame(m_updateTimer)) {
        m_updateTimer.stop();
        m_updateCount = -1;
        checkCurrentStation();
        status().m_channelMap = 2;
        retuneSelectedStation();
        trace.info(sFormat, subscriptionStatusText(status()));
        CSPHSDARSTunerStub::notify(SDARS_NOTIFY_SUBSCRIPTION);
    } else if (event.m_timer->isSame(m_radioTextTimer)) {
        const unsigned char station = currentStation().m_number;
        m_radioTextTimer.stop();
        if (m_storedRadioText.m_station == station
            && radioText().m_station != m_storedRadioText.m_station) {
            radioText() = m_storedRadioText;
            printRadioText(0, m_storedRadioText);
            CSPHSDARSTunerStub::notify(SDARS_NOTIFY_RADIO_TEXT);
        }
    }
}
