/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CErrorEnvironmentC1Ev=0x08c7aa10 _ZN17CErrorEnvironmentD1Ev=0x08c7aa60 */
#include "CPDiagHdd.h"

enum { SMART_PASSED = 0, SMART_NOT_TESTED = 2 };
enum { STATUS_NOTIFIED = 1, STATUS_DENOTIFIED = 2, STATUS_UPDATED = 3 };
enum { RESULT_DATA = 512, RESULT_INVALID = 513, RESULT_ERROR = 516, RESULT_BUSY = 517 };
enum { DTC_NO_SIGNAL_COMMUNICATION = 55, DRIVE_STATE_ALL = 7, UPDATE_WRITTEN = 0x80000002, UPDATE_DRIVE_STATE = 0x8000000f };
enum { KEY_SMART_VALUES = 0x20662, KEY_SMART_THRESHOLDS = 0x20663, KEY_SMART_LOG = 0x20664 };

extern const CHBTraceInfo traceReportStatus __asm__("d_09ce1eac");
extern const CHBTraceInfo traceTimer __asm__("d_09ce1ed0");
extern const CHBTraceInfo traceWritten __asm__("d_09ce1e7c");
extern const CHBTraceInfo tracePersistenceEvent __asm__("d_09ce1e64");
extern const CHBTraceInfo traceErrorMemory __asm__("d_09ce1eb8");
extern const char sTestPassed[] __asm__("s_095940a0");
extern const char sNotTested[] __asm__("s_095940e8");
extern const char sTestFailed[] __asm__("s_095940fc");
extern const char sTick[] __asm__("s_09594144");
extern const char sValuesWritten[] __asm__("s_095941d4");
extern const char sValuesFailed[] __asm__("s_09594204");
extern const char sThresholdsWritten[] __asm__("s_09594230");
extern const char sThresholdsFailed[] __asm__("s_09594264");
extern const char sLogWritten[] __asm__("s_09594294");
extern const char sLogFailed[] __asm__("s_095942bc");
extern const char sBusy[] __asm__("s_095942e0");
extern const char sError[] __asm__("s_09594338");
extern const char sInvalid[] __asm__("s_09594390");
extern const char sUnknownResult[] __asm__("s_095943e4");
extern const char sStatusUpdated[] __asm__("s_095944a0");
extern const char sNumber[] __asm__("s_095944c0");
extern const char sInitiate[] __asm__("s_095944c4");
extern const char sUnexpectedDtc[] __asm__("s_0959450c");
extern const char sDenotified[] __asm__("s_09594520");
extern const char sNotified[] __asm__("s_09594538");
extern const char sUnknownStatus[] __asm__("s_09594550");

void CPDiagHdd::reportStatus()
{
    CHBTrace trace(&traceReportStatus);
    int status = m_smartTest.getStatus();
    switch (status) {
    case SMART_PASSED:
        trace.info(sTestPassed);
        m_errorMemory.setStatus(DTC_NO_SIGNAL_COMMUNICATION, 0, CErrorEnvironment());
        m_statusRequested = 0;
        break;
    case SMART_NOT_TESTED:
        trace.info(sNotTested);
        break;
    default:
        m_errorMemory.setStatus(DTC_NO_SIGNAL_COMMUNICATION, 1, CErrorEnvironment());
        trace.info(sTestFailed);
        m_statusRequested = 0;
        break;
    }
}

void CPDiagHdd::processTimerEvent()
{
    CHBTrace trace(&traceTimer);
    trace.info(sTick, m_tick);
    switch (m_tick) {
    case 0:
        m_smartTest.readDrive();
        m_tick++;
        break;
    case 1:
        m_smartTest.checkDrive();
        m_tick++;
        break;
    default:
        m_tick++;
        if (m_tick > 9) {
            m_tick = 0;
            m_cycles++;
        }
        break;
    }
    if (m_lastStatus != m_smartTest.getStatus() || m_statusRequested == 1) {
        m_lastStatus = m_smartTest.getStatus();
        reportStatus();
    }
    if (m_driveStateRequested)
        m_hddManager->requestDriveState(&m_hddConsumer, DRIVE_STATE_ALL);
    if (m_cycles > 8)
        m_timer->stop();
}

void CPDiagHdd::handlePersistenceWritten(unsigned updateID, int key)
{
    CHBTrace trace(&traceWritten);
    if (updateID == UPDATE_WRITTEN) {
        if (key == KEY_SMART_VALUES) {
            if (m_persistence->getWriteError() == 0)
                trace.info(sValuesWritten);
            else
                trace.info(sValuesFailed);
            handlePersistenceDone(1);
        }
        if (key == KEY_SMART_THRESHOLDS) {
            if (m_persistence->getWriteError() == 0)
                trace.info(sThresholdsWritten);
            else
                trace.info(sThresholdsFailed);
            handlePersistenceDone(1);
        }
        if (key == KEY_SMART_LOG) {
            if (m_persistence->getWriteError() == 0)
                trace.info(sLogWritten);
            else
                trace.info(sLogFailed);
            handlePersistenceDone(1);
        }
    }
}

void CPDiagHdd::processPersistenceEvent(const CPersistenceEvent &event)
{
    CHBTrace trace(&tracePersistenceEvent);
    unsigned updateID = event.m_updateID;
    int key = m_persistence->getKey();
    switch (event.m_result) {
    case RESULT_BUSY:
        trace.info(sBusy, updateID, key);
        break;
    case RESULT_ERROR:
        trace.info(sError, updateID, key);
        break;
    case RESULT_INVALID:
        trace.info(sInvalid, updateID, key);
        break;
    case RESULT_DATA: {
        int state = m_persistence->getState();
        int error = m_persistence->getError();
        if (state == 2) {
            if (error == 0)
                handlePersistenceWritten(updateID, key);
        }
        break;
    }
    default:
        trace.info(sUnknownResult, updateID);
        break;
    }
}

void CPDiagHdd::onErrorMemoryStatus(const CErrorCodeList &codes, const int &status)
{
    CHBTrace trace(&traceErrorMemory);
    switch (status) {
    case STATUS_UPDATED:
        trace.info(sStatusUpdated);
        for (int i = 0; i < codes.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(sNumber, codes[i]);
            if (codes[i] == DTC_NO_SIGNAL_COMMUNICATION) {
                trace.info(sInitiate);
                m_tick = 0;
                m_statusRequested = 1;
            } else if (trace.isEnabled(64)) {
                trace.debug(sUnexpectedDtc, codes[i]);
            }
        }
        m_hddManager->subscribe(UPDATE_DRIVE_STATE, &m_hddConsumer);
        m_hddManager->requestDriveState(&m_hddConsumer, DRIVE_STATE_ALL);
        break;
    case STATUS_DENOTIFIED:
        trace.info(sDenotified);
        break;
    case STATUS_NOTIFIED:
        trace.info(sNotified);
        break;
    default:
        trace.info(sUnknownStatus, status);
        break;
    }
}
