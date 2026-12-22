/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN22CHBSqlJobCloseDatabaseC1EiiP14CHBSqlDatabasei=0x083202d0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBThreadC1EPKci=0x08c77d14 _Znwj=0x0807e738 */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBDmsSqlServiceJobs.h"
#include "CHBTrace.h"

enum { SQL_DATABASE_SHUTDOWN = 52, SQL_DATABASE_DIAGNOSIS = 53 };

enum { DMS_EVENT_CLOSE_SOURCE = 4720 };

extern const CHBTraceInfo tiExecuteJob __asm__("d_09cd8b5c");
extern const CHBTraceInfo tiHandleErrorOutput __asm__("d_09cd8b2c");
extern const char workerName[] __asm__("s_09486e58");
extern const char jobNotExecuted[] __asm__("s_09486e74");
extern const char errorOccurred[] __asm__("s_09486d08");
extern const CHBDmsJobId invalidJob __asm__("d_09d0ad54");

CHBSqlResult CHBDmsSqlServiceImpl::state() const
{
    CHBSqlResult result(SQL_OK);
    if (m_isShutdown)
        result.set(SQL_DATABASE_SHUTDOWN);
    else if (m_isDiagnosis)
        result.set(SQL_DATABASE_DIAGNOSIS);
    return result;
}

CHBDmsStatus CHBDmsSqlServiceImpl::sourceState() const
{
    CHBDmsStatus result(SQL_OK);
    if (m_isShutdown)
        result.set(SQL_DATABASE_SHUTDOWN);
    else if (m_isDiagnosis)
        result.set(SQL_DATABASE_DIAGNOSIS);
    return result;
}

int CHBDmsSqlServiceImpl::contains(const CHBString &text, const CHBString &pattern) const
{
    CHBStringIterator end = text.end();
    CHBStringIterator position = text.find(pattern);
    if (position != end)
        return 1;
    return 0;
}

void CHBDmsSqlServiceImpl::completeShutdown()
{
    if (--m_shutdownJobs == 0) {
        CHBDmsAdministrationStub *stub = this;
        stub->resumeRequest(m_shutdownRequest);
        stub->sendShutdownResult(m_shutdownResult, m_shutdownText);
    }
}

void CHBDmsSqlServiceImpl::storeShutdownError(const CHBString &message, const CHBDmsStatus &result)
{
    if (result.m_code && !m_shutdownResult.m_code) {
        m_shutdownResult.m_code = result.m_code;
        m_shutdownText = message;
    }
}

void CHBDmsSqlServiceImpl::reportError(const CHBString &function, int code, const CHBString &message)
{
    CHBTrace trace(&tiHandleErrorOutput);
    trace.info(errorOccurred, function.c_str(), code, message.c_str());
}

void CHBDmsSqlServiceImpl::startJob(CHBSqlJob *job)
{
    CHBTrace trace(&tiExecuteJob);
    if (!m_worker)
        m_worker = new CHBThread(workerName, 1);
    m_job = m_worker->start(job);
    if (invalidJob == m_job)
        trace.info(jobNotExecuted);
}

int CHBDmsSqlServiceImpl::closeDatabase(int request)
{
    if (m_worker && m_isOpen) {
        m_isClosing = 1;
        startJob(new CHBSqlJobCloseDatabase(request, m_id, m_database, 0));
        return 1;
    }
    return 0;
}

void CHBDmsSqlServiceImpl::requestCloseSource()
{
    CHBDmsStatus result = sourceState();
    bool ok = result.isOk();
    CHBDmsSourceStub *stub = this;
    if (!ok) {
        stub->sendCloseResult(result);
    } else {
        m_request = stub->newRequest();
        m_id = DMS_EVENT_CLOSE_SOURCE;
        closeDatabase(m_request);
    }
}

void CHBDmsSqlServiceImpl::requestRemoveDatabase()
{
    CHBSqlResult result = state();
    if (result.m_code) {
        sendTransactionResult(result);
        return;
    }
    if (m_isOpen && !m_isClosing) {
        m_id = DMS_EVENT_DATABASE_JOB;
        m_request = newRequest();
        startJob(new CHBSqlJobCloseDatabase(m_request, m_id, m_database, 1));
    } else {
        result.set(SQL_DATABASE_NOT_OPEN);
        sendTransactionResult(result);
    }
}
