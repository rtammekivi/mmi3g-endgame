/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSDARSTunerPresCtrl.h"

extern const CHBTraceInfo traceSendSelectOperatingMode __asm__("d_09d04fdc");
extern const CHBTraceInfo traceDeviceDisconnected __asm__("d_09d050f0");
extern const CHBTraceInfo traceProcessResultSelectOperatingMode __asm__("d_09d050b4");
extern const CHBTraceInfo traceRequestToneFrequencies __asm__("d_09d0512c");
extern const CHBTraceInfo traceSendSelectStation __asm__("d_09d04fe8");
extern const CHBTraceInfo traceRequestTriggerDebugCommand __asm__("d_09d05120");
extern const CHBTraceInfo traceSelectStation __asm__("d_09d04fa0");
extern const CHBTraceInfo traceRetuneSelectedStation __asm__("d_09d04fac");
extern const char sSendSelectOperatingModeInvalidSelectionModeUnableToSend[] __asm__("s_096e7bf4");
extern const char sProcessResultSelectOperatingModeCurrentStatus[] __asm__("s_096e7c38");
extern const char sProcessResultSelectOperatingModeNoErrorOccuredSelectionDone[] __asm__("s_096e7c6c");
extern const char sProcessResultSelectOperatingModeErrorOccuredSelectionFailed[] __asm__("s_096e7cb4");
extern const char sProcessResultSelectOperatingModeNewStatus[] __asm__("s_096e7cfc");
extern const char sSendSelectStationDeviceNotConnectedUnableToSend[] __asm__("s_096e7f2c");
extern const char sSendSelectStation[] __asm__("s_096e7f74");
extern const char sSendSelectStationInvalidSelectionModeUnableToSend[] __asm__("s_096e7f88");
extern const char sRequestTriggerDebugCommandUnknownCommand[] __asm__("s_096e83f4");
extern const char sSelectStation[] __asm__("s_096e8424");
extern const char sGciUpdateRunningUnableToSelectStation[] __asm__("s_096e8434");
extern const char sTheRequestedStationDoesNotExistUnable[] __asm__("s_096e8490");
extern const char sTheRequestedStationIsNotSubscribedUnable[] __asm__("s_096e84cc");
extern const char sStationListIsEmptySelectAnyway[] __asm__("s_096e8508");
extern const char sSelectStationCallSendMethod[] __asm__("s_096e8530");
extern const char sSelectStationTheRequestIsQueuedBecauseThere[] __asm__("s_096e8554");
extern const char sRetuneSelectedStationAStationIsAlreadyQueued[] __asm__("s_096e85ac");
extern const char sRetuneSelectedStationSelectThePreviouslySelectedStation[] __asm__("s_096e85e0");
extern const char sRetuneSelectedStationCallSelectStation[] __asm__("s_096e8620");
extern const char sRetuneSelectedStationSelectionRunningButUnableToFinish[] __asm__("s_096e864c");
extern const char sRetuneSelectedStationCurrentlyNoSelectionRunningUnableTo[] __asm__("s_096e869c");

void CSDARSTunerPresCtrl::sendVersionRequest(unsigned char system)
{
    m_debugStatus = 1;
    m_debugTimer.start(1000, 1);
    m_tuner->debugCommand()->setSystem(system);
    m_tuner->debugCommand()->start(2);
}

void CSDARSTunerPresCtrl::sendSelectOperatingMode(const CSDARSSelection &selection)
{
    CHBTrace trace(&traceSendSelectOperatingMode);
    int mode;
    bool valid = true;
    switch (selection.m_mode) {
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 2;
        break;
    case 3:
        mode = 3;
        break;
    case 4:
        mode = 4;
        break;
    default:
        valid = false;
        break;
    }
    if (valid) {
    m_operatingModeStatus = 1;
    m_operatingModeTimer.start(1000, 1);
    m_tuner->operatingMode()->setMode(mode);
    m_tuner->operatingMode()->setStation(selection.m_station);
    m_tuner->operatingMode()->start(2);
    } else {
        trace.warning(sSendSelectOperatingModeInvalidSelectionModeUnableToSend);
    }
}

void CSDARSTunerPresCtrl::sendToneFrequencies(const CSDARSFrequencies &frequencies)
{
    const unsigned short right = frequencies.m_right;
    m_tuner->toneFrequencies()->setRight(right);
    const unsigned short left = frequencies.m_left;
    m_tuner->toneFrequencies()->setLeft(left);
    m_tuner->toneFrequencies()->set(2);
}

void CSDARSTunerPresCtrl::resetEngineering()
{
    m_tuner->bitErrorRate()->request();
    m_requestedFrequencies.clear();
    sendToneFrequencies(m_requestedFrequencies);
}

void CSDARSTunerPresCtrl::deviceDisconnected()
{
    CHBTrace trace(&traceDeviceDisconnected);
    setDeviceState(1);
    m_deviceConnected = 0;
    m_audioAvailable = 0;
    m_audioPending = 0;
    m_versionSystem = -1;
    m_updateCount = -1;
    m_updateId = 0;
    m_stationPositions.clear();
    m_categoryPositions.clear();
    m_stationListTimer.stop();
    m_categoryListTimer.stop();
    m_selectStationTimer.stop();
    m_operatingModeTimer.stop();
    m_debugTimer.stop();
    m_notificationTimer.stop();
    m_updateTimer.stop();
    m_radioTextTimer.stop();
    m_selectStationStatus = 0;
    m_operatingModeStatus = 0;
    m_debugStatus = 0;
    m_tuner->serviceProvider()->reset();
    m_tuner->electronicCode()->reset();
    m_tuner->categoryList()->reset();
    m_tuner->signalQuality()->reset();
    m_tuner->stationList()->reset();
    m_tuner->currentStationInfo()->reset();
    m_tuner->radioText()->reset();
    m_tuner->electronicCodeDataModule()->reset();
    m_tuner->selectStation()->reset();
    m_tuner->subscriptionStatus()->reset();
    m_tuner->subscriptionStatus()->request();
    m_tuner->categoryList()->request();
    m_tuner->stationList()->request();
    m_tuner->currentStationInfo()->request();
    m_tuner->radioText()->request();
    m_tuner->signalQuality()->request();
    resetEngineering();
    clearRadioTexts();
    m_storedRadioText.clear();
}

void CSDARSTunerPresCtrl::updateOperatingMode()
{
    if (m_tuner->operatingMode()->m_mode.getValue() == 3)
        m_tuner->bitErrorRate()->refresh();
    else
        m_tuner->bitErrorRate()->request();
    if (m_tuner->operatingMode()->m_mode.getValue() == 2) {
        if (m_requestedFrequencies.isValid()) {
            sendToneFrequencies(m_requestedFrequencies);
            m_requestedFrequencies.clear();
        }
    } else {
        m_requestedFrequencies.clear();
        if (frequencies().isValid())
            sendToneFrequencies(m_requestedFrequencies);
    }
}

void CSDARSTunerPresCtrl::processResultSelectOperatingMode(int error)
{
    CHBTrace trace(&traceProcessResultSelectOperatingMode);
    m_operatingModeTimer.stop();
    printRequestStatus(sProcessResultSelectOperatingModeCurrentStatus, m_operatingModeStatus);
    if (error == 0) {
        trace.info(sProcessResultSelectOperatingModeNoErrorOccuredSelectionDone);
        updateOperatingMode();
    } else {
        trace.warning(sProcessResultSelectOperatingModeErrorOccuredSelectionFailed);
        resetEngineering();
    }
    m_operatingModeStatus = 0;
    printRequestStatus(sProcessResultSelectOperatingModeNewStatus, m_operatingModeStatus);
}

void CSDARSTunerPresCtrl::requestToneFrequencies(const int &on, const unsigned short &right,
                                                 const unsigned short &left)
{
    CHBTrace trace(&traceRequestToneFrequencies);
    if (on == 1) {
        m_requestedFrequencies.set(right, left);
        if (m_operatingMode != 2) {
            requestSelectOperatingMode(2, 0);
        } else {
            sendToneFrequencies(m_requestedFrequencies);
            m_requestedFrequencies.clear();
        }
    } else if (on == 2) {
        m_requestedFrequencies.clear();
        if (m_operatingMode == 2)
            requestSelectOperatingMode(1, 0);
    }
}

void CSDARSTunerPresCtrl::sendSelectStation()
{
    CHBTrace trace(&traceSendSelectStation);
    if (m_deviceConnected == 0) {
        trace.warning(sSendSelectStationDeviceNotConnectedUnableToSend);
        setSelectionState(1);
    } else {
    int mode = 0;
    printSelection(sSendSelectStation, m_requested.m_mode, m_requested.m_station);
    switch (m_requested.m_mode) {
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 2;
        break;
    case 3:
        mode = 3;
        break;
    case 4:
        mode = 4;
        break;
    }
    if (mode != 0) {
        m_selectStationStatus = 1;
        m_selectStationTimer.start(1000, 1);
        m_sent = m_requested;
        m_tuner->selectStation()->setMode(mode);
        m_tuner->selectStation()->setStation(m_requested.m_station);
        m_tuner->selectStation()->start(2);
        setSelectionState(1);
    } else {
        trace.warning(sSendSelectStationInvalidSelectionModeUnableToSend);
        m_requested.clear();
        setSelectionState(4);
    }
    }
}

void CSDARSTunerPresCtrl::requestTriggerDebugCommand(const int &command, const int &param1, const int &param2)
{
    CHBTrace trace(&traceRequestTriggerDebugCommand);
    switch (command) {
    case 1:
        printStationList();
        break;
    case 2:
        printCategoryList();
        break;
    case 3:
        printRadioText(0, m_radioText);
        break;
    case 4:
        printBer();
        break;
    case 5:
        printOperatingMode();
        break;
    case 6:
        printVersions();
        break;
    case 7:
        printRadioTexts();
        break;
    case 100:
        requestSelectStation((int)(unsigned)param1, param2);
        break;
    case 200:
        m_audioManagement->requestConnection(16, 0);
        m_audioPending = 1;
        break;
    default:
        trace.warning(sRequestTriggerDebugCommandUnknownCommand);
        break;
    }
}

static inline int isAbort(int mode)
{
    return mode == 5 || mode == 0;
}

void CSDARSTunerPresCtrl::selectStation(int mode, unsigned char station)
{
    CHBTrace trace(&traceSelectStation);
    printSelection(sSelectStation, mode, station);
    m_requested.clear();
    if (isAbort(mode)) {
        if (m_selectStationTimer.isRunning() == 1)
            m_selectStationStatus = 2;
        else
            setSelectionState(2);
    } else if (status().m_channelMap == 1) {
        trace.warning(sGciUpdateRunningUnableToSelectStation);
        setSelectionState(6);
        m_requested.set(mode, station);
    } else {
    if (mode == 3 || mode == 4) {
        int index = findStation(station, mode == 3);
        if (index == -1) {
            trace.warning(sTheRequestedStationDoesNotExistUnable);
            setSelectionState(4);
            return;
        }
        if (index >= 0 && stationList().at(index).m_subscribed != 2) {
            trace.warning(sTheRequestedStationIsNotSubscribedUnable);
            setSelectionState(5);
            return;
        }
        if (index == -2)
            trace.info(sStationListIsEmptySelectAnyway);
    }
    m_requested.set(mode, station);
    if (!m_selectStationTimer.isRunning()) {
        trace.info(sSelectStationCallSendMethod);
        sendSelectStation();
    } else {
        trace.info(sSelectStationTheRequestIsQueuedBecauseThere);
        setSelectionState(1);
    }
    }
}

static inline int isPending(int mode)
{
    return mode != 0 && mode != 5;
}

void CSDARSTunerPresCtrl::retuneSelectedStation()
{
    CHBTrace trace(&traceRetuneSelectedStation);
    bool retune = false;
    if (isPending(m_requested.m_mode)) {
        trace.info(sRetuneSelectedStationAStationIsAlreadyQueued);
        retune = true;
    } else if (currentStation().isValid() == 1) {
        trace.info(sRetuneSelectedStationSelectThePreviouslySelectedStation);
        m_requested.m_mode = 4;
        m_requested.m_station = currentStation().m_sid;
        retune = true;
    }
    if (retune) {
        trace.info(sRetuneSelectedStationCallSelectStation);
        selectStation(m_requested.m_mode, m_requested.m_station);
    } else {
        m_requested.clear();
        if (m_selectionPending == 1) {
            trace.warning(sRetuneSelectedStationSelectionRunningButUnableToFinish);
            setSelectionState(4);
        } else {
            trace.info(sRetuneSelectedStationCurrentlyNoSelectionRunningUnableTo);
        }
    }
}
