/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN22CDiagDVDTestExecuteJobC1Ea=0x085e1d64 _ZN22CDiagDVDTestExecuteJobnwEj=0x0807e738 */
#include "CPDiagDVDTest.h"

enum { MODE_EXTENDED = 2, MODE_SHORT = 3, STATUS_PASSED = 1, STATUS_RUNNING = 255, REASON_STOPPED = 2 };

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceStart __asm__("d_09ce1d94");
extern const CHBTraceInfo traceStop __asm__("d_09ce1d88");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09ce1d70");
extern const char sFile[] __asm__("s_09593408");
extern const char sStart[] __asm__("s_095933ec");
extern const char sNoMemory[] __asm__("s_0959341c");
extern const char sWrongSignal[] __asm__("s_0959345c");
extern const char sStop[] __asm__("s_095934b0");
extern const char sProcessEvent[] __asm__("s_095934cc");
extern const char sTimeout[] __asm__("s_09593524");
extern const char sProgress[] __asm__("s_09593548");
extern const char sDataRate[] __asm__("s_09593570");

void CPDiagDVDTest::startDVDTest(const unsigned short &mode)
{
    CHBTrace trace(&traceStart);
    if (mode == MODE_EXTENDED || mode == MODE_SHORT) {
        trace.info(sStart);
        CDiagDVDTestExecuteJob *job = new CDiagDVDTestExecuteJob(mode);
        if (job) {
            updateStatus(STATUS_RUNNING);
            updateProgress(0);
            updateMinRate(0);
            updateMaxRate(0);
            updateAverageRate(0);
            updateDefectBlocks(0);
            updateCountBlocks(0);
            updateCurrentDataRate(0);
            CTestResultHandler::enable();
            CTestTimeoutHandler::enable();
            CTestProgressHandler::enable();
            CTestDataRateHandler::enable();
            m_job = m_thread->add(job);
        } else {
            hbAssertFailed(114, sFile);
            trace.error(sNoMemory);
            responseTest(0);
        }
    } else {
        trace.warning(sWrongSignal);
        responseTest(0);
    }
}

void CPDiagDVDTest::stopDVDTest()
{
    CHBTrace trace(&traceStop);
    trace.info(sStop);
    if (m_timer->isActive())
        m_timer->stop();
    if (m_thread->cancel(m_job))
        responseTest(0);
    else
        abortDVDTest(REASON_STOPPED);
    responseStopped();
}

void CPDiagDVDTest::processResult(const CTestResultEvent &event)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(sProcessEvent);
    if (m_timer->isActive())
        m_timer->stop();
    while (0) {}
    const CDVDTestResult &result = event.m_result;
    int progress = 0;
    if (result.m_status == STATUS_PASSED)
        progress = 100;
    updateProgress(progress);
    updateStatus(result.m_status);
    updateMinRate(result.m_minRate);
    updateMaxRate(result.m_maxRate);
    updateAverageRate(result.m_averageRate);
    updateDefectBlocks(result.getDefectBlocks());
    updateCountBlocks(result.getCountBlocks());
    updateCurrentDataRate(0);
    CTestProgressHandler::disable();
    CTestTimeoutHandler::disable();
    CTestResultHandler::disable();
    CTestDataRateHandler::disable();
    responseTest(progress != 0);
    m_thread->start();
}

void CPDiagDVDTest::processTimeout(const CTestTimeoutEvent &event)
{
    CHBTrace trace(&traceProcessEvent);
    m_timeout = event.m_timeout;
    trace.info(sTimeout, m_timeout * 90 / 100);
    m_timer->start(m_timeout * 90 / 100, 1);
}

void CPDiagDVDTest::processProgress(const CTestProgressEvent &event)
{
    CHBTrace trace(&traceProcessEvent);
    if (trace.isEnabled(64))
        trace.debug(sProgress, event.m_progress);
    updateProgress(event.getProgress());
}

void CPDiagDVDTest::processDataRate(const CTestDataRateEvent &event)
{
    CHBTrace trace(&traceProcessEvent);
    if (trace.isEnabled(64))
        trace.debug(sDataRate, event.m_dataRate);
    updateCurrentDataRate(event.m_dataRate);
    m_timer->start(m_timeout * 90 / 100, 1);
}
