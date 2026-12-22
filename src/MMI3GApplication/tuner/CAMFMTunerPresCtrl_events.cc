/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CAMFMTunerPresCtrl.h"

extern const CHBTraceInfo tracePersistencyEvent __asm__("d_09cfac70");
extern const CHBTraceInfo traceCheckReceivedStation __asm__("d_09cfaa0c");
extern const CHBTraceInfo traceHDTunerEvent __asm__("d_09cfaa3c");
extern const CHBTraceInfo traceTestData __asm__("d_09cfaac0");
extern const CHBTraceInfo traceDeviceState __asm__("d_09cfaad8");
extern const char sUPDIDResponseStoreGeneralData[] __asm__("s_0962c564");
extern const char sAllDataStoredSendResponse[] __asm__("s_0962c584");
extern const char sUnexpectedCSGPersistencyNotificationEvent[] __asm__("s_0962c5a8");
extern const char sCheckReceivedStationSendNotification[] __asm__("s_0962d578");
extern const char sIncrementCounter[] __asm__("s_0962d5a4");
extern const char sCheckReceivedStationTheCurrentStationIsNOTThe[] __asm__("s_0962d5bc");
extern const char sCheckReceivedStationThereIsNoRequestedStationQueued[] __asm__("s_0962d614");
extern const char sCheckReceivedStationAutostoreIsCurrentlyRunningWeWait[] __asm__("s_0962d668");
extern const char sSGHDTunerUPDIDModeProcessHDMode[] __asm__("s_0962d0cc");
extern const char sDefault[] __asm__("s_0962c558");
extern const char sProcessDeviceStateNewStatusReady[] __asm__("s_0962d6d0");
extern const char sNot[] __asm__("s_0962d6c8");
extern const char sEmpty[] __asm__("s_0962d120");
extern const char sResetRetryCounterAndTimer[] __asm__("s_0962d6f8");
extern const char sProcessDeviceStateRequestHDHardwareCheckHDSoftwareVersion[] __asm__("s_0962d718");
extern const char sProcessDeviceStateRequestRegionCode[] __asm__("s_0962d758");
extern const char sRecalRequestSwitchLinkingDeviceUsage[] __asm__("s_0962d784");
extern const char sDeviceWasNotAvailableNowCallRequestSelectStationHD[] __asm__("s_0962d7ac");
extern const char sCallCheckReceivedStation[] __asm__("s_0962d7e8");
extern const char sProcessDeviceStateAutostoreIsActive[] __asm__("s_0962d804");

void CAMFMTunerPresCtrl::processPersistencyEvent(const CHBUpdateEvent &event)
{
    CHBTrace trace(&tracePersistencyEvent);
    if (event.id == 0x80000000) {
        trace.info(sUPDIDResponseStoreGeneralData);
        CSGPersistencyProxy *persistency = m_persistency;
        int status = persistency->storeStatus;
        unsigned char key = persistency->storedKey;
        if (status == 2) {
            switch (key) {
            case 1:
                m_fmListStored = 0;
                break;
            case 2:
                m_mwListStored = 0;
                break;
            case 3:
                m_lwListStored = 0;
                break;
            }
        }
        if (m_fmListStored == 0 && m_mwListStored == 0 && m_lwListStored == 0) {
            trace.info(sAllDataStoredSendResponse);
            responseStoreGeneralData(CHBString(m_persistencyName));
        }
    } else {
        trace.warning(sUnexpectedCSGPersistencyNotificationEvent);
    }
}

void CAMFMTunerPresCtrl::checkReceivedStation(int frequency, unsigned short pi)
{
    CHBTrace trace(&traceCheckReceivedStation);
    if (!isAutostoreRunning(m_autostoreState)) {
        if (isStationRequested()) {
            int waveband = checkWaveband(frequency, pi);
            int requestedWaveband = checkWaveband(m_requestedFrequency, m_requestedPi);
            if (m_requestedFrequency == frequency || (pi != 0 && m_requestedPi == pi)
                || isRetried(m_retryCounter, waveband, requestedWaveband)) {
                CSPHAMFMTunerStub *stub = this;
                clearRequestedStation();
                trace.info(sCheckReceivedStationSendNotification);
                stub->notifyChanged(0xc0000000);
                sendSelectStationResponse(REQUEST_DONE);
                switch (stub->hdMode) {
                case 1:
                case 3:
                    m_stationHDActive = 1;
                    break;
                }
            } else {
                if (waveband == requestedWaveband) {
                    m_retryCounter++;
                    trace.info(sIncrementCounter, m_retryCounter);
                }
                trace.info(sCheckReceivedStationTheCurrentStationIsNOTThe);
                requestSelectStation(m_requestedFrequency, m_requestedPi);
            }
        } else {
            trace.info(sCheckReceivedStationThereIsNoRequestedStationQueued);
            CSPHAMFMTunerStub::notifyChanged(0xc0000000);
        }
    } else {
        trace.info(sCheckReceivedStationAutostoreIsCurrentlyRunningWeWait);
    }
}

void CAMFMTunerPresCtrl::processHDTunerEvent(const CHBUpdateEvent &event)
{
    CHBTrace trace(&traceHDTunerEvent);
    if (event.id == 0xc0000000) {
        CSGHDTunerProxy *hdTuner = m_hdTuner;
        int status = hdTuner->modeStatus;
        const int &mode = hdTuner->mode;
        if (status == 2) {
            CSPHAMFMTunerStub *stub = this;
            int &hdMode = stub->hdMode;
            if (trace.isEnabled(64))
                trace.debug(sSGHDTunerUPDIDModeProcessHDMode, mode);
            hdMode = mode;
            stub->notifyChanged(0xc000000a);
            switch (hdMode) {
            case 1:
            case 3:
                if (m_fmListReceived == 1 || m_fmListLoaded == 1)
                    stub->notifyChanged(0xc0000002);
                break;
            }
            switch (stub->hdMode) {
            case 0:
            case 2:
                m_lastSubChannel = 1;
                m_sendStationInfoHD = 1;
                m_stationHDActive = 0;
                break;
            default: {
                const SStation &station = stub->activeStation;
                if (station.waveband == WAVEBAND_FM)
                    m_stationHDActive = 1;
                break;
            }
            }
        }
    } else {
        trace.info(sDefault, event.id);
    }
}

void CAMFMTunerPresCtrl::processTestData()
{
    CHBTrace trace(&traceTestData);
    CSGAMFMTunerEngineeringProxy *engineering = m_engineering;
    int status = engineering->testDataStatus;
    const STestData &data = engineering->testData;
    if (status == 2) {
        switch (data.type) {
        case 0: {
            CSPHAMFMTunerEngineeringStub *stub = this;
            stub->setTestMode(1);
            break;
        }
        case 1: {
            CSPHAMFMTunerEngineeringStub *stub = this;
            stub->setTestMode(2);
            stub->testDataA.set(data.values);
            stub->testDataA.changed();
            stub->notifyEngineeringChanged(0xc0000005);
            break;
        }
        case 2: {
            CSPHAMFMTunerEngineeringStub *stub = this;
            stub->setTestMode(3);
            stub->testDataB.setIndex(data.index);
            stub->testDataB.set(data.values);
            stub->testDataB.changed();
            stub->notifyEngineeringChanged(0xc0000006);
            break;
        }
        case 3: {
            CSPHAMFMTunerEngineeringStub *stub = this;
            stub->setTestMode(4);
            stub->testDataC.set(data.values);
            stub->testDataC.changed();
            stub->notifyEngineeringChanged(0xc0000007);
            break;
        }
        case 4: {
            CSPHAMFMTunerEngineeringStub *stub = this;
            stub->setTestMode(5);
            stub->testDataD.set(data.values);
            stub->testDataD.changed();
            stub->notifyEngineeringChanged(0xc0000008);
            break;
        }
        case 5: {
            CSPHAMFMTunerEngineeringStub *stub = this;
            stub->setTestMode(6);
            stub->testDataE.setIndex(data.index);
            stub->testDataE.set(data.values);
            stub->testDataE.changed();
            stub->notifyEngineeringChanged(0xc0000009);
            break;
        }
        case 8: {
            CSPHAMFMTunerEngineeringStub *stub = this;
            stub->setTestMode(7);
            stub->testDataF.setIndex(data.index);
            stub->testDataF.set(data.values);
            stub->testDataF.changed();
            stub->notifyEngineeringChanged(0xc000000a);
            if (m_engineeringActive == 1 && m_testMode == 8) {
                if (data.index == 0) {
                    m_testModeIndex = 1;
                    m_engineering->setTestMode(m_testMode, 1);
                } else {
                    requestSetTestMode(1);
                }
            }
            break;
        }
        }
    }
}

void CAMFMTunerPresCtrl::processDeviceState()
{
    CHBTrace trace(&traceDeviceState);
    CSGAMFMTunerProxy *tuner = m_tuner;
    int status = tuner->deviceStatus;
    int ready = tuner->deviceReady;
    if (status == 2) {
        trace.info(sProcessDeviceStateNewStatusReady, ready == 0 ? sNot : sEmpty);
        if (ready == 0) {
            trace.info(sResetRetryCounterAndTimer);
            m_retryCounter = 0;
            m_retryTimer->stop();
        } else if (hasBecomeReady(m_deviceReady, ready)) {
            trace.info(sProcessDeviceStateRequestHDHardwareCheckHDSoftwareVersion);
            m_hdDevice->hardwareCheck()->request(1);
            m_hdDevice->softwareVersion()->request(1);
            m_hdDevice->blending()->setMode(0);
            m_hdDevice->blending()->request(1);
            trace.info(sProcessDeviceStateRequestRegionCode);
            m_engineering->requestRegionCode((CEngineeringClient *)this);
            if (m_linkingDeviceUsage != 0) {
                trace.info(sRecalRequestSwitchLinkingDeviceUsage);
                requestSwitchLinkingDeviceUsage(m_linkingDeviceUsage);
            }
            if ((m_requestedFrequencyHD != 0 || m_requestedPiHD != 0) && m_requestedSubChannel != 0) {
                trace.info(sDeviceWasNotAvailableNowCallRequestSelectStationHD);
                requestSelectStationHD(m_requestedFrequencyHD, m_requestedSubChannel, m_requestedPiHD);
            } else {
                trace.info(sCallCheckReceivedStation);
                CSPHAMFMTunerStub *stub = this;
                const SStation &station = stub->activeStation;
                checkReceivedStation(station.frequency, station.pi);
            }
            if (isAutostoreRunning(m_autostoreState)) {
                trace.info(sProcessDeviceStateAutostoreIsActive);
                m_autostoreState = 3;
                m_autostoreTimer->start(1000, 1);
                m_tuner->requestAbortAutostore();
            }
        }
        m_deviceReady = ready;
        setDeviceState(ready == 1 ? 3 : 1);
    }
}

void CAMFMTunerPresCtrl::requestTriggerDebugCommand(const int &command, const int &param1, const int &param2)
{
    switch (command) {
    case 0:
        printDebugHelp();
        break;
    case 1:
        requestSelectStation(int(param1), param2);
        break;
    case 2:
        requestSeekStation(int(param1));
        break;
    case 3:
        requestAutostore(int(param1));
        break;
    case 4:
        requestSwitchAF(param1 != 0);
        break;
    case 5:
        requestTuneWaveband(int(param1));
        break;
    case 6:
        requestSwitchAnnouncement(param1);
        break;
    case 7:
        requestAbortAnnouncement(int(param1));
        break;
    case 9:
        requestTuneFrequencySteps(param1);
        break;
    case 10:
        requestSwitchREG(int(param1));
        break;
    case 11:
        requestSetTestMode(int(param1));
        break;
    case 12:
        requestSetTestModeIndex(param1);
        break;
    case 13:
        requestSwitchBackgroundTuner(int(param1));
        break;
    case 14:
        requestSetTunerFrequency(int(param1), param2);
        break;
    case 15:
        printStationList();
        break;
    case 16:
        printStationList(WAVEBAND_MW);
        break;
    case 17:
        printStationList(WAVEBAND_LW);
        break;
    case 18:
        requestSelectStationHD(int(param1), 1, param2);
        break;
    case 97:
        CSPHAMFMTunerStub::notifyChanged(0xc0000002);
        break;
    case 98:
        CSPHAMFMTunerStub::notifyChanged(0xc0000000);
        break;
    }
}
