/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12STuneStationC1Ev=0x08445f9c _ZN12STuneStationD1Ev=0x08445fcc */
#include "CAMFMTunerPresCtrl.h"

extern const CHBTraceInfo traceAutostoreProcessing __asm__("d_09cfab50");
extern const CHBTraceInfo traceSelectStation __asm__("d_09cfac4c");
extern const CHBTraceInfo traceTuneWaveband __asm__("d_09cfac64");
extern const CHBTraceInfo traceActiveStation __asm__("d_09cfaaf0");
extern const CHBTraceInfo traceSelectStationHDResult __asm__("d_09cfaa60");
extern const CHBTraceInfo traceTimerEvent __asm__("d_09cfac7c");
extern const char sProcessAutostoreProcessingStatusNotAvailableSoWeAssume[] __asm__("s_0962d830");
extern const char sProcessAutostoreProcessing[] __asm__("s_0962d87c");
extern const char sIDLE[] __asm__("s_0962c678");
extern const char sRUNNING[] __asm__("s_0962c610");
extern const char sUNKNOWN[] __asm__("s_0962c608");
extern const char sProcessAutostoreProcessingResponseRUNNING[] __asm__("s_0962d89c");
extern const char sProcessAutostoreProcessingResponseDONE[] __asm__("s_0962d8cc");
extern const char sProcessAutostoreProcessingResponseABORTED[] __asm__("s_0962d8f8");
extern const char sRequestSelectStationFrequencyPI[] __asm__("s_0962d928");
extern const char sRequestSelectStationStoreRequestedStation[] __asm__("s_0962d958");
extern const char sRequestSelectStationCallRequestTuneStationOfDeviceController[] __asm__("s_0962d988");
extern const char sRequestSelectStationAutostoreIsRunningWaitUntilIt[] __asm__("s_0962d9cc");
extern const char sRequestTuneWavebandRequestedWaveband[] __asm__("s_0962da1c");
extern const char sRequestTuneWavebandClearStoredStation[] __asm__("s_0962da4c");
extern const char sRequestTuneWavebandIgnoreBecauseFollowingMasterActive[] __asm__("s_0962da78");
extern const char sProcessActiveStationCurrentWaveband[] __asm__("s_0962dab4");
extern const char sProcessActiveStationRequestedWaveband[] __asm__("s_0962dae0");
extern const char sStationNameReplaced[] __asm__("s_0962db10");
extern const char sNot[] __asm__("s_0962d400");
extern const char sEmpty[] __asm__("s_0962d120");
extern const char sProcessActiveStation[] __asm__("s_0962db30");
extern const char sErrorOcurred[] __asm__("s_0962db9c");
extern const char sYes[] __asm__("s_0962d000");
extern const char sNo[] __asm__("s_0962d004");
extern const char sSendSELECTSTATIONSTATUSFAILUREToHMI[] __asm__("s_0962dbb0");
extern const char sSendSELECTSTATIONSTATUSDONEToHMI[] __asm__("s_0962dbdc");
extern const char sProcessTimerEventTriggerSystemRestart[] __asm__("s_0962dc04");
extern const char sProcessTimerEventNoOnOffProxyAvailable[] __asm__("s_0962dc30");
extern const char sProcessTimerEventSelectStationHDTimeoutNeitherProcessingNorResult[] __asm__("s_0962dc60");

extern int onOffHandle __asm__("d_09a39d2c");

class COnOffProxy {
public:
    void requestRestart(const int &mode) __asm__("FUN_0876b7b8");
};

COnOffProxy *getOnOffProxy(int handle) __asm__("FUN_0876b654");
void releaseOnOffProxy(int handle) __asm__("FUN_0876b6b0");

void CAMFMTunerPresCtrl::processAutostoreProcessing()
{
    CHBTrace trace(&traceAutostoreProcessing);
    CSGAMFMTunerProxy *tuner = m_tuner;
    int status = tuner->autostoreStatus;
    const int &autostoreState = tuner->autostoreState;
    int state = autostoreState;
    if (status != 2) {
        trace.info(sProcessAutostoreProcessingStatusNotAvailableSoWeAssume);
        state = 0;
    }
    trace.info(sProcessAutostoreProcessing, state == 0 ? sIDLE : state == 1 ? sRUNNING : sUNKNOWN);
    if (state == 1) {
        if (isAutostoreIdle(m_autostoreState)) {
            trace.info(sProcessAutostoreProcessingResponseRUNNING);
            m_autostoreState = 2;
            responseAutostore(REQUEST_RUNNING);
        }
    } else {
        CSPHAMFMTunerStub *stub = this;
        const SStation &station = stub->activeStation;
        m_autostoreTimer->stop();
        int oldState = m_autostoreState;
        switch (oldState) {
        case 2:
        case 3:
            if (oldState == 2) {
                trace.info(sProcessAutostoreProcessingResponseDONE);
                stub->responseAutostore(REQUEST_DONE);
            } else {
                trace.info(sProcessAutostoreProcessingResponseABORTED);
                stub->responseAutostore(REQUEST_ABORTED);
            }
            m_autostoreState = 4;
            checkReceivedStation(station.frequency, station.pi);
            break;
        }
    }
}

void CAMFMTunerPresCtrl::requestSelectStation(const int &frequency, const unsigned short &pi)
{
    CHBTrace trace(&traceSelectStation);
    trace.info(sRequestSelectStationFrequencyPI, frequency, pi);
    m_stationHDActive = 0;
    m_sendStationHD = 1;
    m_sendStationInfoHD = 1;
    m_seekDone = 0;
    m_requestedFrequencyHD = 0;
    m_requestedPiHD = 0;
    m_requestedSubChannel = 0;
    m_lastFrequencyHD = frequency;
    m_lastSubChannel = 1;
    m_stationHDDone = 1;
    if (m_seekMode != 0) {
        switch (m_seekState) {
        case 1:
        case 2:
            m_seekState = 3;
            m_seekTimer->start(1000, 1);
            break;
        }
        m_seekMode = 0;
    }
    if (m_followingMasterActive == 0 || m_linkingDevice == 1) {
        int waveband = checkWaveband(frequency, pi);
        trace.info(sRequestSelectStationStoreRequestedStation);
        storeRequestedStation(frequency, pi);
        if (waveband != 0) {
            if (waveband != m_currentWaveband || (waveband != m_requestedWaveband && m_requestedWaveband != 0))
                m_requestedWaveband = waveband;
            if (!isAutostoreRunning(m_autostoreState) || waveband != m_currentWaveband) {
                STuneStation station;
                station.frequency = frequency;
                station.pi = pi;
                trace.info(sRequestSelectStationCallRequestTuneStationOfDeviceController);
                m_tuner->requestTuneStation(station);
                m_retryTimer->start(800, 1);
            } else {
                trace.info(sRequestSelectStationAutostoreIsRunningWaitUntilIt);
            }
            sendSelectStationResponse(REQUEST_RUNNING);
            return;
        }
    }
    sendSelectStationResponse(REQUEST_FAILURE);
}

void CAMFMTunerPresCtrl::requestTuneWaveband(const int &waveband)
{
    CHBTrace trace(&traceTuneWaveband);
    if (trace.isEnabled(64))
        trace.debug(sRequestTuneWavebandRequestedWaveband, getWavebandName(waveband));
    if (m_followingMasterActive == 0 || m_linkingDevice == 1) {
        m_requestedWaveband = waveband;
        if (isStationRequested()) {
            int requested = checkWaveband(m_requestedFrequency, m_requestedPi);
            if (requested != 0 && requested != waveband) {
                trace.info(sRequestTuneWavebandClearStoredStation);
                clearRequestedStation();
                sendSelectStationResponse(REQUEST_ABORTED);
            }
        }
        m_tuner->requestTuneWaveband(toDeviceWaveband(waveband));
    } else {
        trace.warning(sRequestTuneWavebandIgnoreBecauseFollowingMasterActive);
        responseTuneWaveband(REQUEST_FAILURE);
    }
}

void CAMFMTunerPresCtrl::processActiveStation()
{
    CHBTrace trace(&traceActiveStation);
    if (m_stationHDActive == 1)
        return;
    CSGAMFMTunerProxy *tuner = m_tuner;
    int status = tuner->activeStationStatus;
    const SDeviceActiveStation &device = tuner->activeStation;
    if (status == 2) {
        CSPHAMFMTunerStub *stub = this;
        SStation &station = stub->activeStation;
        switch (device.waveband) {
        case 0:
            m_currentWaveband = WAVEBAND_FM;
            break;
        case 2:
            m_currentWaveband = WAVEBAND_MW;
            break;
        case 3:
            m_currentWaveband = WAVEBAND_LW;
            break;
        default:
            return;
        }
        if (trace.isEnabled(64))
            trace.debug(sProcessActiveStationCurrentWaveband, getWavebandName(m_currentWaveband));
        if (trace.isEnabled(64))
            trace.debug(sProcessActiveStationRequestedWaveband, getWavebandName(m_requestedWaveband));
        convertStation(device.station, station, m_currentWaveband);
        unsigned short pi = station.pi;
        m_currentPi = pi;
        if (station.getFlags().rds == 0 && m_currentWaveband == WAVEBAND_FM) {
            if (pi != 0) {
                int replaced = replaceStationName(pi, station);
                if (trace.isEnabled(64))
                    trace.debug(sStationNameReplaced, station.name.c_str(), !replaced ? sNot : sEmpty);
                if (!replaced)
                    station.getFlags().rds = 0;
                else
                    station.getFlags().rds = 1;
            }
        }
        if (trace.isEnabled(64))
            trace.debug(sProcessActiveStation, stationToString(station));
        if (m_requestedWaveband != 0) {
            if (m_requestedWaveband == m_currentWaveband)
                m_requestedWaveband = 0;
            else
                requestTuneWaveband(m_requestedWaveband);
        }
        checkReceivedStation(station.frequency, station.pi);
    }
}

void CAMFMTunerPresCtrl::handleSelectStationHDResult(int error)
{
    CHBTrace trace(&traceSelectStationHDResult);
    m_selectHDTimer->stop();
    trace.info(sErrorOcurred, error == 1 ? sYes : sNo);
    if (error == 1) {
        if (m_stationHDDone == 0) {
            trace.info(sSendSELECTSTATIONSTATUSFAILUREToHMI);
            sendSelectStationResponse(REQUEST_FAILURE);
            m_requestedFrequencyHD = 0;
            m_requestedPiHD = 0;
            m_requestedSubChannel = 0;
        }
    } else if (handleActiveHDStation() == 1) {
        handleAdditionalStationInfoHD();
        if (m_stationHDDone == 0) {
            trace.info(sSendSELECTSTATIONSTATUSDONEToHMI);
            sendSelectStationResponse(REQUEST_DONE);
            m_stationHDDone = 1;
            m_requestedFrequencyHD = 0;
            m_requestedPiHD = 0;
            m_requestedSubChannel = 0;
        }
    } else {
        m_selectHDTimer->start(1300, 1);
    }
}

void CAMFMTunerPresCtrl::processTimerEvent(const CHBTimerEvent &event)
{
    CHBTrace trace(&traceTimerEvent);
    if (*event.timer == *m_retryTimer) {
        m_retryTimer->stop();
        CSPHAMFMTunerStub *stub = this;
        const SStation &station = stub->activeStation;
        checkReceivedStation(station.frequency, station.pi);
    } else if (*event.timer == *m_restartTimer) {
        m_restartTimer->stop();
        COnOffProxy *onOff = getOnOffProxy(onOffHandle);
        if (onOff != 0) {
            trace.info(sProcessTimerEventTriggerSystemRestart);
            onOff->requestRestart(1);
            releaseOnOffProxy(onOffHandle);
        } else {
            trace.error(sProcessTimerEventNoOnOffProxyAvailable);
        }
    } else if (*event.timer == *m_diagTimer) {
        m_diagPollingStatus = 1;
        m_engineering->requestFieldStrength((CEngineeringClient *)this, 1);
    } else if (*event.timer == *m_seekTimer) {
        m_tuner->requestAbortSeek();
        processSeekProcessing();
    } else if (*event.timer == *m_autostoreTimer) {
        m_tuner->requestAbortAutostore();
        processAutostoreProcessing();
    } else if (*event.timer == *m_selectHDTimer) {
        trace.warning(sProcessTimerEventSelectStationHDTimeoutNeitherProcessingNorResult, 1300);
        m_selectHDTimer->stop();
        handleSelectStationHDResult(1);
    }
}
