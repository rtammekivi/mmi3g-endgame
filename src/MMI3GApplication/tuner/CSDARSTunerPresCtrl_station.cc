/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSDARSTunerPresCtrl.h"

extern const CHBTraceInfo traceCheckCurrentStation __asm__("d_09d04fb8");
extern const CHBTraceInfo traceProcessResultSelectStation __asm__("d_09d050c0");
extern const CHBTraceInfo traceEndOfStationListDetected __asm__("d_09d05018");
extern const char sSelectedChannelHasBeenChangedByGci[] __asm__("s_096e8328");
extern const char sSelectedChannelNoLongerPartOfList[] __asm__("s_096e8358");
extern const char sProcessResultSelectStationCurrentStatus[] __asm__("s_096e88e4");
extern const char sProcessResultSelectStation[] __asm__("s_096e8910");
extern const char sProcessResultSelectStationNoErrorOccuredSelectionDone[] __asm__("s_096e892c");
extern const char sProcessResultSelectStationChannelUnsubscribedSelectionFailed[] __asm__("s_096e896c");
extern const char sProcessResultSelectStationGciUpdateRunningSelectionFailed[] __asm__("s_096e89b4");
extern const char sStationListIsEmptyRetryAnyway[] __asm__("s_096e89f8");
extern const char sTheRequestedStationWasNotSelectedBut[] __asm__("s_096e8a20");
extern const char sTheRequestedStationDoesNotExistAnymore[] __asm__("s_096e8a78");
extern const char sTheRequestedStationDoesNotExistUnable[] __asm__("s_096e8490");
extern const char sProcessResultSelectStationDeviceReportedErrorSelectionFailed[] __asm__("s_096e8abc");
extern const char sProcessResultSelectStationWaitForAbortAbortDone[] __asm__("s_096e8b04");
extern const char sProcessResultSelectStationMostErrorOccuredTryAgain[] __asm__("s_096e8b40");
extern const char sCallSelectStationAgain[] __asm__("s_096e8b80");
extern const char sStationSelectionFinished[] __asm__("s_096e8b9c");
extern const char sProcessResultSelectStationNewStatus[] __asm__("s_096e8bb8");
extern const char sFormat[] __asm__("s_096e7db0");
extern const char sSupscriptionUpdateWasRunningStoppedNow[] __asm__("s_096e8ce8");
extern const char sEndOfStationListDetectedStationListReceivedNowStartingTo[] __asm__("s_096e8d18");

int CSDARSTunerPresCtrl::findStation(unsigned char station, bool byNumber)
{
    CSDARSStationList &stations = m_stationList;
    if (stations.count() == 0)
        return -2;
    if (!byNumber) {
        for (int i = 0; i < stations.count(); ++i) {
            if (stations[i].m_sid == station)
                return i;
        }
    } else {
        for (int i = 0; i < stations.count(); ++i) {
            if (stations[i].m_number == station)
                return i;
        }
    }
    return -1;
}

void CSDARSTunerPresCtrl::checkCurrentStation()
{
    CHBTrace trace(&traceCheckCurrentStation);
    if (!m_selectStationTimer.isRunning()) {
        CSDARSStationList &stations = stationList();
        CSDARSStation &current = currentStation();
        for (int i = 0; i < stations.count(); ++i) {
            if (stations[i].m_sid == current.m_sid) {
                if (!(stations[i] == current)) {
                    trace.info(sSelectedChannelHasBeenChangedByGci);
                    current = stations[i];
                    printStation(0, current);
                    CSPHSDARSTunerStub::notify(SDARS_NOTIFY_CURRENT_STATION);
                }
                return;
            }
        }
        trace.info(sSelectedChannelNoLongerPartOfList);
        current.clear();
        printStation(0, current);
        CSPHSDARSTunerStub::notify(SDARS_NOTIFY_CURRENT_STATION);
    }
}

static inline int isUsable(int index)
{
    return index >= 0 || index == -2;
}

void CSDARSTunerPresCtrl::processResultSelectStation(int error)
{
    int state = 4;
    CHBTrace trace(&traceProcessResultSelectStation);
    m_selectStationTimer.stop();
    bool retry = false;
    printRequestStatus(sProcessResultSelectStationCurrentStatus, m_selectStationStatus);
    printSelection(sProcessResultSelectStation, m_requested.m_mode, m_requested.m_station);
    if (error == 0) {
        const CSelectStationProperty &property = m_tuner->m_selectStation;
        switch (property.m_result.getValue()) {
        case 8:
            trace.info(sProcessResultSelectStationNoErrorOccuredSelectionDone);
            state = 3;
            break;
        case 3:
            trace.warning(sProcessResultSelectStationChannelUnsubscribedSelectionFailed);
            state = 5;
            break;
        case 9:
            trace.warning(sProcessResultSelectStationGciUpdateRunningSelectionFailed);
            state = 6;
            break;
        case 1:
        case 2:
            if ((m_requested == m_sent) == 1 && (m_sent.m_mode == 3 || m_sent.m_mode == 4)) {
                int index = findStation(m_sent.m_station, m_requested.m_mode == 3);
                if (isUsable(index)) {
                    if (index == -2) {
                        trace.info(sStationListIsEmptyRetryAnyway);
                    } else {
                        trace.warning(sTheRequestedStationWasNotSelectedBut);
                    }
                    state = 1;
                    retry = true;
                } else {
                    trace.warning(sTheRequestedStationDoesNotExistAnymore);
                }
            } else {
                trace.warning(sTheRequestedStationDoesNotExistUnable);
            }
            break;
        default:
            trace.warning(sProcessResultSelectStationDeviceReportedErrorSelectionFailed);
            break;
        }
    } else if (m_selectStationStatus == 2) {
        trace.info(sProcessResultSelectStationWaitForAbortAbortDone);
        state = 2;
    } else {
        trace.warning(sProcessResultSelectStationMostErrorOccuredTryAgain);
        retry = true;
    }
    if (!retry && m_requested == m_sent)
        m_requested.clear();
    m_sent.clear();
    if (m_requested.m_mode != 0) {
        trace.info(sCallSelectStationAgain);
        selectStation(m_requested.m_mode, m_requested.m_station);
    } else {
        trace.info(sStationSelectionFinished);
        m_selectStationStatus = 0;
        setSelectionState(state);
    }
    printRequestStatus(sProcessResultSelectStationNewStatus, m_selectStationStatus);
}

void CSDARSTunerPresCtrl::endOfStationListDetected()
{
    CHBTrace trace(&traceEndOfStationListDetected);
    m_stationListTimer.stop();
    m_stationListReceived = 1;
    updateStationList();
    if (m_updateCount >= 0) {
        CSDARSStatus &status = this->status();
        if (status.m_percentage == 100) {
            m_updateCount = -1;
            checkCurrentStation();
            status.m_channelMap = 2;
            retuneSelectedStation();
        } else {
            status.m_percentage = 100;
            m_updateTimer.start(800, 1);
        }
        trace.info(sFormat, subscriptionStatusText(status));
        CSPHSDARSTunerStub::notify(SDARS_NOTIFY_SUBSCRIPTION);
    }
    if (status().m_updateRunning == 1) {
        status().m_updateRunning = 2;
        CSPHSDARSTunerStub::notify(SDARS_NOTIFY_SUBSCRIPTION);
        trace.info(sSupscriptionUpdateWasRunningStoppedNow);
    }
    if (m_versionSystem == -1) {
        m_versionSystem = 0;
        m_versions.clear();
        trace.info(sEndOfStationListDetectedStationListReceivedNowStartingTo);
        sendVersionRequest(m_versionSystem);
    }
}

bool CSDARSTunerPresCtrl::isStationValid(unsigned number, unsigned sid)
{
    return ((number != 255) | ((sid != 255) & (sid != 0))) && ((number != 0) | (sid != 255)) && (number | sid) != 0;
}
