/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CErrorEnvironmentC1Ev=0x08c7aa10 _ZN17CErrorEnvironmentD1Ev=0x08c7aa60 _ZThn308_N29CSelfDiagnosisTriggerPresCtrl12processEventEv=0x0895c5dc _ZThn124_N29CSelfDiagnosisTriggerPresCtrl20responseAntennaStateERKiRKj=0x0895c6b4 _ZThn180_N29CSelfDiagnosisTriggerPresCtrl18errorStatusChangedERK14CErrorCodeListRKi=0x0895cdb8 */
#include "CSelfDiagnosisTriggerPresCtrl.h"

extern const CHBTraceInfo traceRequestSetTriggerMode __asm__("d_09d0522c");
extern const CHBTraceInfo traceRequestSetDiagMode __asm__("d_09d05220");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d05208");
extern const CHBTraceInfo traceResponseAntennaState __asm__("d_09d051fc");
extern const CHBTraceInfo traceErrorStatusChanged __asm__("d_09d05214");
extern const char sRequestSetSelfDiagnosisTriggerModeRequestedUnknownMode[] __asm__("s_096ea584");
extern const char sRequestSetDiagModeRequestedUnknownMode[] __asm__("s_096ea5c0");
extern const char sProjectPresctrlCollectSelfDiagnosisTriggerProcessEvent5Second[] __asm__("s_096ea5ec");
extern const char sInterfaceOfSGTelephonyDevicePhoneReportedCommError[] __asm__("s_096ea634");
extern const char sAntennaOkay[] __asm__("s_096ea670");
extern const char sAntennaNotConnected[] __asm__("s_096ea680");
extern const char sUnknownAntennaState[] __asm__("s_096ea698");
extern const char sAntennaShort[] __asm__("s_096ea6b0");
extern const char sGotStatusNotifiedOrCleared[] __asm__("s_096ea718");
extern const char sFormat[] __asm__("s_096ea738");
extern const char sUnexpectedDtc[] __asm__("s_096ea73c");
extern const char sGotStatusDenotified[] __asm__("s_096ea750");
extern const char sErrormemorySendUnknownStatus[] __asm__("s_096ea768");

void CSelfDiagnosisTriggerPresCtrl::requestSetTriggerMode(const int &mode)
{
    CHBTrace trace(&traceRequestSetTriggerMode);
    switch (mode) {
    case 0:
        m_timer->start(1000, -1);
        updateTriggerMode(0);
        break;
    case 1:
        m_timer->stop();
        m_seconds = 0;
        updateTriggerMode(1);
        break;
    default:
        trace.error(sRequestSetSelfDiagnosisTriggerModeRequestedUnknownMode);
        break;
    }
}

void CSelfDiagnosisTriggerPresCtrl::requestSetDiagMode(const int &mode)
{
    CHBTrace trace(&traceRequestSetDiagMode);
    switch (mode) {
    case 0:
        updateDiagMode(0);
        break;
    case 1:
        updateDiagMode(1);
        break;
    default:
        trace.error(sRequestSetDiagModeRequestedUnknownMode);
        break;
    }
}

void CSelfDiagnosisTriggerPresCtrl::processEvent()
{
    CHBTrace trace(&traceProcessEvent);
    if (++m_seconds % 3 == 0 && triggerMode() == 0)
        requestAntennaState();
    if (m_seconds % 5 == 0)
        trace.info(sProjectPresctrlCollectSelfDiagnosisTriggerProcessEvent5Second);
    if (m_seconds == 1800) {
        if (triggerMode() == 1)
            requestAntennaState();
        m_seconds = 1;
    }
}

void CSelfDiagnosisTriggerPresCtrl::responseAntennaState(const int &error, const unsigned &state)
{
    CHBTrace trace(&traceResponseAntennaState);
    m_pending = 0;
    if (error) {
        trace.error(sInterfaceOfSGTelephonyDevicePhoneReportedCommError);
    } else if (m_firstState == 1) {
        m_firstState = 0;
        switch (state) {
        case 0:
            trace.info(sAntennaOkay);
            m_shortStatus = 1;
            setStatus(DTC_ANTENNA_SHORT, 0, CErrorEnvironment());
            m_openStatus = 1;
            setStatus(DTC_ANTENNA_OPEN, 0, CErrorEnvironment());
            break;
        case 1:
        case 2:
            trace.info(sAntennaOkay);
            m_shortStatus = 0;
            setStatus(DTC_ANTENNA_SHORT, 1, CErrorEnvironment());
            m_openStatus = 1;
            setStatus(DTC_ANTENNA_OPEN, 0, CErrorEnvironment());
            break;
        case 3:
            trace.info(sAntennaNotConnected);
            m_shortStatus = 1;
            setStatus(DTC_ANTENNA_SHORT, 0, CErrorEnvironment());
            m_openStatus = 0;
            setStatus(DTC_ANTENNA_OPEN, 1, CErrorEnvironment());
            break;
        default:
            trace.info(sUnknownAntennaState);
            break;
        }
    } else {
        switch (state) {
        case 0:
            trace.info(sAntennaOkay);
            if (m_shortStatus != 1) {
                m_shortStatus = 1;
                setStatus(DTC_ANTENNA_SHORT, 0, CErrorEnvironment());
            }
            if (m_openStatus != 1) {
                m_openStatus = 1;
                setStatus(DTC_ANTENNA_OPEN, 0, CErrorEnvironment());
            }
            break;
        case 1:
        case 2:
            trace.info(sAntennaShort);
            if (m_shortStatus != 0) {
                m_shortStatus = 0;
                setStatus(DTC_ANTENNA_SHORT, 1, CErrorEnvironment());
            }
            if (m_openStatus != 1) {
                m_openStatus = 1;
                setStatus(DTC_ANTENNA_OPEN, 0, CErrorEnvironment());
            }
            break;
        case 3:
            trace.info(sAntennaNotConnected);
            if (m_shortStatus != 1) {
                m_shortStatus = 1;
                setStatus(DTC_ANTENNA_SHORT, 0, CErrorEnvironment());
            }
            if (m_openStatus != 0) {
                m_openStatus = 0;
                setStatus(DTC_ANTENNA_OPEN, 1, CErrorEnvironment());
            }
            break;
        default:
            trace.info(sUnknownAntennaState);
            break;
        }
    }
}

void CSelfDiagnosisTriggerPresCtrl::errorStatusChanged(const CErrorCodeList &codes, const int &status)
{
    CHBTrace trace(&traceErrorStatusChanged);
    switch (status) {
    case 1:
    case 3:
        trace.info(sGotStatusNotifiedOrCleared);
        for (int i = 0; i < codes.count(); ++i) {
            if (trace.isEnabled(64))
                trace.debug(sFormat, codes[i]);
            switch (codes[i]) {
            case DTC_ANTENNA_SHORT:
            case DTC_ANTENNA_OPEN:
                if (m_pending == 0) {
                    m_pending = 1;
                    m_firstState = 1;
                    requestAntennaState();
                }
                break;
            default:
                if (trace.isEnabled(64))
                    trace.debug(sUnexpectedDtc, codes[i]);
                break;
            }
        }
        break;
    case 2:
        trace.info(sGotStatusDenotified);
        break;
    default:
        trace.info(sErrormemorySendUnknownStatus, status);
        break;
    }
}
