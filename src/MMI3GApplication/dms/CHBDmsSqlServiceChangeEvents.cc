/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN18CHBSqlJobGetSchemaC1EiiP14CHBSqlDatabase=0x0831979c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 */
/* asmtree-syms: */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBDmsSqlServiceEvents.h"
#include "CHBDmsSqlServiceJobs.h"

enum {
    DMS_EVENT_CREATE_SOURCE = 4716,
    DMS_EVENT_CREATE_TABLE = 4717,
    DMS_EVENT_DELETE = 4718,
    DMS_EVENT_CLOSE_SOURCE = 4720,
    DMS_EVENT_STATEMENTS = 4721
};

extern const char closeEvent[] __asm__("s_094871b8");
extern const char attachEvent[] __asm__("s_094871e4");
extern const char openEvent[] __asm__("s_09487210");
extern const char executeEvent[] __asm__("s_0948723c");
extern const char explicitEvent[] __asm__("s_09487274");
extern const char alreadyText[] __asm__("s_094872a4");
extern const char multiTransactionEvent[] __asm__("s_094872ac");
extern const char transactionEvent[] __asm__("s_094872e4");

void CHBDmsSqlServiceImpl::processEvent(const CHBDmsJobMessage<CHBSqlJobCloseDatabaseEvent> &message)
{
    m_isClosing = 0;
    m_isOpen = 0;
    const CHBSqlResult &result = message.m_event.m_result;
    const int code = result.m_code;
    if (code) {
        const CHBString &text = message.m_event.m_message;
        reportError(CHBString(closeEvent), code, text);
    } else {
        m_files.clear();
        refreshSources();
    }
    const CHBSqlJobCloseDatabaseEvent &job = message.m_event;
    if (job.m_id == DMS_EVENT_DATABASE_JOB) {
        resumeRequest(job.m_client);
        sendTransactionResult(message.m_event.m_result);
    } else if (job.m_id == DMS_EVENT_CLOSE_SOURCE) {
        CHBDmsSourceStub *stub = this;
        stub->resumeRequest(job.m_client);
        CHBDmsStatus status = message.m_event.m_result.status();
        stub->sendCloseResult(status);
    } else if (job.m_id == DMS_EVENT_SHUTDOWN) {
        if (!m_shutdownResult.m_code) {
            CHBDmsStatus status = message.m_event.m_result.status();
            storeShutdownError(message.m_event.m_message, status);
        }
        completeShutdown();
    } else if (job.m_id == DMS_EVENT_DIAGNOSIS) {
        if (!m_shutdownResult.m_code) {
            CHBDmsStatus status = message.m_event.m_result.status();
            storeShutdownError(message.m_event.m_message, status);
        }
    } else {
        m_stateMachine.closed();
    }
}

void CHBDmsSqlServiceImpl::processEvent(const CHBDmsJobMessage<CHBSqlJobAttachDetachEvent> &message)
{
    const CHBSqlJobAttachDetachEvent &job = message.m_event;
    const CHBSqlResult &result = message.m_event.m_result;
    const int code = result.m_code;
    if (code) {
        const CHBString &text = message.m_event.m_message;
        reportError(CHBString(attachEvent), code, text);
    } else {
        if (job.m_version != m_schemaVersion) {
            m_schemaVersion = job.m_version;
            if (m_database && !m_isClosing)
                startJob(new CHBSqlJobGetSchema(0, 0, m_database));
            refreshSources();
        }
    }
    if (job.m_id == DMS_EVENT_DATABASE_JOB) {
        resumeRequest(job.m_client);
        sendTransactionResult(message.m_event.m_result);
    } else if (job.m_id == DMS_EVENT_SHUTDOWN) {
        if (!m_shutdownResult.m_code) {
            CHBDmsStatus status = message.m_event.m_result.status();
            storeShutdownError(message.m_event.m_message, status);
        }
        completeShutdown();
    } else if (job.m_id == DMS_EVENT_DIAGNOSIS) {
        if (!m_shutdownResult.m_code) {
            CHBDmsStatus status = message.m_event.m_result.status();
            storeShutdownError(message.m_event.m_message, status);
        }
    }
}

void CHBDmsSqlServiceImpl::processEvent(const CHBDmsJobMessage<CHBSqlJobOpenDatabaseEvent> &message)
{
    const CHBSqlJobOpenDatabaseEvent &job = message.m_event;
    const CHBSqlResult &result = message.m_event.m_result;
    const int code = result.m_code;
    if (code) {
        const CHBString &text = message.m_event.m_message;
        reportError(CHBString(openEvent), code, text);
        m_isOpen = 0;
    }
    if (job.m_id == DMS_EVENT_DATABASE_JOB) {
        resumeRequest(job.m_client);
        sendTransactionResult(result);
    } else if (job.m_id == DMS_EVENT_CREATE_SOURCE) {
        CHBDmsSourceStub *stub = this;
        stub->resumeRequest(job.m_client);
        CHBDmsStatus status = result.status();
        stub->sendCreateResult(status);
    } else if (job.m_id == DMS_EVENT_SHUTDOWN) {
        if (!m_shutdownResult.m_code) {
            CHBDmsStatus status = result.status();
            storeShutdownError(message.m_event.m_message, status);
        }
        completeShutdown();
    } else if (job.m_id == DMS_EVENT_DIAGNOSIS) {
        if (!m_shutdownResult.m_code) {
            CHBDmsStatus status = result.status();
            storeShutdownError(message.m_event.m_message, status);
        }
    }
    if (!message.m_event.m_result.code()) {
        m_schemaVersion = message.m_event.m_schema.m_version;
        m_files.clear();
        const CHBSqlSchemaTable &tables = message.m_event.m_schema.m_tables[0];
        for (int i = 0; i < tables.count(); i++)
            m_files.append(tables[i].m_name);
        refreshSources();
    }
}

void CHBDmsSqlServiceImpl::processEvent(const CHBDmsJobMessage<CHBSqlJobExecuteWithoutTransactionEvent> &message)
{
    const CHBSqlJobExecuteWithoutTransactionEvent &job = message.m_event;
    removeJob(message.m_event.m_name);
    const CHBSqlResult &result = message.m_event.m_result;
    const int code = result.m_code;
    if (code) {
        const CHBString &text = message.m_event.m_message;
        reportError(CHBString(executeEvent), code, text);
    } else {
        if (job.m_version != m_schemaVersion) {
            m_schemaVersion = job.m_version;
            if (m_database && !m_isClosing)
                startJob(new CHBSqlJobGetSchema(0, 0, m_database));
        }
    }
    if (job.m_id == DMS_EVENT_DATABASE_JOB) {
        resumeRequest(job.m_client);
        sendTransactionResult(message.m_event.m_result, job.lastId(), job.changes());
        notifyChanges(job.m_client);
    }
}

void CHBDmsSqlServiceImpl::processEvent(const CHBDmsJobMessage<CHBSqlJobExecuteExplicitEvent> &message)
{
    const CHBSqlJobExecuteExplicitEvent &job = message.m_event;
    removeJob(message.m_event.m_name);
    const CHBSqlResult &result = message.m_event.m_result;
    const int code = result.m_code;
    if (code) {
        const CHBString &text = message.m_event.m_message;
        reportError(CHBString(explicitEvent), code, text);
    } else {
        if (job.m_version != m_schemaVersion) {
            m_schemaVersion = job.m_version;
            if (m_database && !m_isClosing)
                startJob(new CHBSqlJobGetSchema(0, 0, m_database));
        }
    }
    if (job.m_id == DMS_EVENT_DATABASE_JOB) {
        resumeRequest(job.m_client);
        if (job.m_id == DMS_EVENT_STATEMENTS)
            sendStatementResult(message.m_event.m_result, message.m_event.m_ids, job.changes());
        else
            sendTransactionResult(message.m_event.m_result, job.lastId(), job.changes());
        notifyChanges(job.m_client);
    }
}

inline int isStatement(int id)
{
    if (id == DMS_EVENT_DATABASE_JOB)
        return 1;
    if (id == DMS_EVENT_STATEMENTS)
        return 1;
    return 0;
}

void CHBDmsSqlServiceImpl::processEvent(const CHBDmsJobMessage<CHBSqlJobExecuteMultiTransactionEvent> &message)
{
    removeJob(message.m_event.m_name);
    CHBSqlResult result = message.m_event.m_result;
    CHBString already(alreadyText);
    if (message.m_event.m_result.code() && contains(message.m_event.m_message, already) == 1)
        result.set(SQL_OK);
    if (result.isOk()) {
        const CHBSqlJobExecuteMultiTransactionEvent &job = message.m_event;
        if (job.m_version != m_schemaVersion) {
            m_schemaVersion = job.m_version;
            if (m_database && !m_isClosing)
                startJob(new CHBSqlJobGetSchema(0, 0, m_database));
        }
    }
    if (!result.isOk()) {
        const int code = message.m_event.m_result.m_code;
        const CHBString &text = message.m_event.m_message;
        reportError(CHBString(multiTransactionEvent), code, text);
    }
    const CHBSqlJobExecuteMultiTransactionEvent &job = message.m_event;
    if (isStatement(job.m_id)) {
        resumeRequest(job.m_client);
        if (job.m_id == DMS_EVENT_STATEMENTS)
            sendStatementResult(result, message.m_event.m_ids, job.changes());
        else
            sendTransactionResult(result, job.lastId(), job.changes());
        notifyChanges(job.m_client);
    } else if (job.m_id == DMS_EVENT_CREATE_TABLE) {
        CHBDmsSourceStub *stub = this;
        stub->resumeRequest(job.m_client);
        CHBDmsStatus status = result.status();
        stub->sendCreateTableResult(status);
    } else if (job.m_id == DMS_EVENT_DELETE) {
        CHBDmsSourceStub *stub = this;
        stub->resumeRequest(job.m_client);
        CHBDmsStatus status = message.m_event.m_result.status();
        stub->sendDeleteResult(status);
    }
}

void CHBDmsSqlServiceImpl::processEvent(const CHBDmsJobMessage<CHBSqlJobExecuteTransactionEvent> &message)
{
    removeJob(message.m_event.m_name);
    CHBSqlResult result = message.m_event.m_result;
    CHBString already(alreadyText);
    if (message.m_event.m_result.code() && contains(message.m_event.m_message, already) == 1)
        result.set(SQL_OK);
    if (result.isOk()) {
        const CHBSqlJobExecuteTransactionEvent &job = message.m_event;
        if (job.m_version != m_schemaVersion) {
            m_schemaVersion = job.m_version;
            if (m_database && !m_isClosing)
                startJob(new CHBSqlJobGetSchema(0, 0, m_database));
        }
    }
    if (!result.isOk()) {
        const int code = message.m_event.m_result.m_code;
        const CHBString &text = message.m_event.m_message;
        reportError(CHBString(transactionEvent), code, text);
    }
    const CHBSqlJobExecuteTransactionEvent &job = message.m_event;
    if (isStatement(job.m_id)) {
        resumeRequest(job.m_client);
        if (job.m_id == DMS_EVENT_STATEMENTS)
            sendStatementResult(result, message.m_event.m_ids, job.changes());
        else
            sendTransactionResult(result, job.lastId(), job.changes());
        notifyChanges(job.m_client);
    } else if (job.m_id == DMS_EVENT_CREATE_TABLE) {
        CHBDmsSourceStub *stub = this;
        stub->resumeRequest(job.m_client);
        CHBDmsStatus status = result.status();
        stub->sendCreateTableResult(status);
    } else if (job.m_id == DMS_EVENT_DELETE) {
        CHBDmsSourceStub *stub = this;
        stub->resumeRequest(job.m_client);
        CHBDmsStatus status = message.m_event.m_result.status();
        stub->sendDeleteResult(status);
    } else if (job.m_id == DMS_EVENT_SHUTDOWN) {
        if (!m_shutdownResult.m_code)
            storeShutdownError(message.m_event.m_message, message.m_event.m_result.status());
        completeShutdown();
    } else if (job.m_id == DMS_EVENT_DIAGNOSIS) {
        if (!m_shutdownResult.m_code)
            storeShutdownError(message.m_event.m_message, message.m_event.m_result.status());
    }
}
