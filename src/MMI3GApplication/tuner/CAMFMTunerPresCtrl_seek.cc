/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN10SStationHDC1Ev=0x08f6c558 _ZN10SStationHDD1Ev=0x08f6c570 */
#include "CAMFMTunerPresCtrl.h"

extern const CHBTraceInfo traceSelectStationResponse __asm__("d_09cfaa24");
extern const CHBTraceInfo traceSeekStationResponse __asm__("d_09cfaa18");
extern const CHBTraceInfo traceTuneFrequencySteps __asm__("d_09cfac58");
extern const CHBTraceInfo traceSeekProcessing __asm__("d_09cfab5c");
extern const CHBTraceInfo traceSeekStation __asm__("d_09cfac40");
extern const CHBTraceInfo traceAutostore __asm__("d_09cfac34");
extern const char sSendResponse[] __asm__("s_0962c618");
extern const char sRUNNING[] __asm__("s_0962c610");
extern const char sDONE[] __asm__("s_0962c5f0");
extern const char sABORTED[] __asm__("s_0962c5f8");
extern const char sFAILURE[] __asm__("s_0962c600");
extern const char sUNKNOWN[] __asm__("s_0962c608");
extern const char sRequestTuneFrequencyStepsSteps[] __asm__("s_0962c62c");
extern const char sRequestTuneFrequencyStepsFailure[] __asm__("s_0962c654");
extern const char sProcessSeekProcessing[] __asm__("s_0962c680");
extern const char sIDLE[] __asm__("s_0962c678");
extern const char sProcessSeekProcessingRunningButItShouldNotAbort[] __asm__("s_0962c69c");
extern const char sRequestSeekStationSeekMode[] __asm__("s_0962c6ec");
extern const char sUP[] __asm__("s_0962c6d8");
extern const char sDOWN[] __asm__("s_0962c6dc");
extern const char sABORT[] __asm__("s_0962c6e4");
extern const char sUNDEFINED[] __asm__("s_0962c5d4");
extern const char sRequestSeekStationFailure[] __asm__("s_0962c710");

void CAMFMTunerPresCtrl::clearRequestedStation()
{
    m_requestedFrequency = 0;
    m_requestedPi = 0;
    m_retryCounter = 0;
    m_retryTimer->stop();
}


extern int lastSelectStatus __asm__("d_09a39d38");
extern int lastSeekStatus __asm__("d_09a39d3c");

void CAMFMTunerPresCtrl::sendSelectStationResponse(int status)
{
    CHBTrace trace(&traceSelectStationResponse);
    if ((status == REQUEST_RUNNING && lastSelectStatus != REQUEST_RUNNING) || (unsigned)status > REQUEST_RUNNING) {
        trace.info(sSendResponse,
                   status == 1 ? sRUNNING : status == 2 ? sDONE : status == 3 ? sABORTED
                       : status == 4 ? sFAILURE : sUNKNOWN);
        lastSelectStatus = status;
        responseSelectStation(status);
    }
}

void CAMFMTunerPresCtrl::sendSeekStationResponse(int status)
{
    CHBTrace trace(&traceSeekStationResponse);
    if ((status == REQUEST_RUNNING && lastSeekStatus != REQUEST_RUNNING) || (unsigned)status > REQUEST_RUNNING) {
        trace.info(sSendResponse,
                   status == 1 ? sRUNNING : status == 2 ? sDONE : status == 3 ? sABORTED
                       : status == 4 ? sFAILURE : sUNKNOWN);
        lastSeekStatus = status;
        responseSeekStation(status);
    }
}

int CAMFMTunerPresCtrl::toDeviceWaveband(int waveband)
{
    int result = -1;
    switch (waveband) {
    case WAVEBAND_FM:
        result = 0;
        break;
    case WAVEBAND_SW:
        result = 1;
        break;
    case WAVEBAND_MW:
        result = 2;
        break;
    case WAVEBAND_LW:
        result = 3;
        break;
    }
    return result;
}

void CAMFMTunerPresCtrl::requestTuneFrequencySteps(const int &steps)
{
    CHBTrace trace(&traceTuneFrequencySteps);
    trace.info(sRequestTuneFrequencyStepsSteps, steps);
    if (m_followingMasterActive == 0 || m_linkingDevice == 1) {
        if (m_requestedFrequency != 0 || m_requestedPi != 0) {
            clearRequestedStation();
            sendSelectStationResponse(REQUEST_ABORTED);
        }
        if (steps < 0) {
            m_tuner->requestStepDown(-steps);
            return;
        }
        if (steps > 0) {
            m_tuner->requestStepUp(steps);
            return;
        }
    }
    trace.warning(sRequestTuneFrequencyStepsFailure);
    responseTuneFrequencySteps(REQUEST_FAILURE);
}

void CAMFMTunerPresCtrl::processSeekProcessing()
{
    CHBTrace trace(&traceSeekProcessing);
    CSGAMFMTunerProxy *tuner = m_tuner;
    int status = tuner->seekStatus;
    const int &seekState = tuner->seekState;
    int state = seekState;
    if (status == 2) {
        trace.info(sProcessSeekProcessing, state == 0 ? sIDLE : state == 1 ? sRUNNING : sUNKNOWN);
        if (state == 0)
            m_seekDone = 0;
        if (state == 1) {
            switch (m_seekState) {
            case 1:
                m_seekState = 2;
                sendSeekStationResponse(REQUEST_RUNNING);
                break;
            case 2:
                break;
            case 0:
            case 3:
            case 4:
                trace.warning(sProcessSeekProcessingRunningButItShouldNotAbort);
                m_seekState = 3;
                m_seekTimer->start(1000, 1);
                m_tuner->requestAbortSeek();
                break;
            }
        } else {
            m_seekTimer->stop();
            switch (m_seekState) {
            case 3:
                m_seekState = 4;
                if (m_seekMode != 0)
                    requestSeekStation(m_seekMode);
                if (m_seekState == 4)
                    sendSeekStationResponse(REQUEST_ABORTED);
                break;
            case 1:
            case 2:
                m_seekState = 4;
                if (m_seekMode != 0)
                    requestSeekStation(m_seekMode);
                if (m_seekState == 4)
                    sendSeekStationResponse(REQUEST_DONE);
                break;
            }
        }
    }
}

void CAMFMTunerPresCtrl::requestSeekStation(const int &mode)
{
    CHBTrace trace(&traceSeekStation);
    trace.info(sRequestSeekStationSeekMode,
               mode == 1 ? sUP : mode == 2 ? sDOWN : mode == 3 ? sABORT : sUNDEFINED);
    int failed = 1;
    if (isStationRequested()) {
        clearRequestedStation();
        sendSelectStationResponse(REQUEST_ABORTED);
    } else if (m_requestedFrequencyHD != 0) {
        sendSelectStationResponse(REQUEST_ABORTED);
    }
    if (m_followingMasterActive == 0 || m_linkingDevice == 1) {
        m_selectHDTimer->stop();
        m_seekDone = 1;
        m_requestedFrequencyHD = 0;
        m_requestedPiHD = 0;
        m_requestedSubChannel = 0;
        m_lastFrequencyHD = 0;
        m_lastSubChannel = 0;
        m_stationHDDone = 1;
        switch (mode) {
        case 1:
        case 2:
            if (m_seekState == 3) {
                m_seekMode = mode;
            } else {
                if (m_seekState != 2) {
                    m_seekState = 1;
                    m_seekTimer->stop();
                }
                if (mode == 1)
                    m_tuner->requestSeek(0, 0);
                else
                    m_tuner->requestSeek(1, 0);
                m_seekMode = 0;
            }
            failed = 0;
            break;
        case 3:
            if (m_seekState == 1 || m_seekState == 2 || m_seekState == 3) {
                m_seekState = 3;
                m_seekTimer->start(1000, 1);
                m_tuner->requestAbortSeek();
                failed = 0;
            }
            m_seekMode = 0;
            break;
        }
    }
    if (failed == 1) {
        trace.warning(sRequestSeekStationFailure);
        sendSeekStationResponse(REQUEST_FAILURE);
    }
}

void CAMFMTunerPresCtrl::requestAutostore(const int &mode)
{
    CHBTrace trace(&traceAutostore);
    int request = mode;
    if ((request == 1 || request == 2) && (m_currentWaveband == WAVEBAND_MW || m_currentWaveband == WAVEBAND_LW)) {
        if (request == 1) {
            m_autostoreState = 2;
            m_autostoreTimer->stop();
            m_stationHDActive = 0;
            m_sendStationHD = 1;
            m_sendStationInfoHD = 1;
            m_seekDone = 0;
            m_requestedFrequencyHD = 0;
            m_requestedPiHD = 0;
            m_requestedSubChannel = 0;
            m_lastFrequencyHD = 0;
            m_lastSubChannel = 0;
            m_stationHDDone = 1;
            m_tuner->requestStartAutostore();
            responseAutostore(REQUEST_RUNNING);
        } else {
            m_autostoreState = 3;
            m_autostoreTimer->start(1000, 1);
            m_tuner->requestAbortAutostore();
        }
    } else {
        responseAutostore(REQUEST_FAILURE);
    }
}
