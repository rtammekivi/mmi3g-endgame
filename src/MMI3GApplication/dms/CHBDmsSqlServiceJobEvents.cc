/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN18CHBSqlJobGetSchemaC1EiiP14CHBSqlDatabase=0x0831979c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 __movstrSI12_i4=0x0804d180 */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBDmsSqlServiceJobs.h"
#include "CHBDmsSqlServiceEvents.h"

enum {
    DMS_EVENT_QUERY = 4712,
    DMS_EVENT_EXPORT = 4713,
    DMS_EVENT_INSERT = 4715,
    DMS_EVENT_DELETE = 4718,
    DMS_EVENT_UPDATE = 4719
};

extern const char metadataEvent[] __asm__("s_09486d50");
extern const char collationEvent[] __asm__("s_09486d7c");
extern const char batchEvent[] __asm__("s_09486db4");
extern const char exportEvent[] __asm__("s_09486de0");
extern const char queryEvent[] __asm__("s_09486e0c");
extern const char backupEvent[] __asm__("s_09486e30");
extern const char createTableEvent[] __asm__("s_09486eb0");

void CHBDmsSqlServiceImpl::processEvent(const CHBDmsJobMessage<CHBSqlJobGetMetadataEvent> &message)
{
    const CHBSqlJobGetMetadataEvent &job = message.m_event;
    const CHBSqlResult &result = message.m_event.m_result;
    const int code = result.m_code;
    if (code) {
        const CHBString &text = message.m_event.m_message;
        reportError(CHBString(metadataEvent), code, text);
    }
    CHBSqlMetadata metadata = message.m_event.m_metadata;
    unsigned freeSize = m_maximumSize - metadata.m_pageCount * metadata.m_pageSize + metadata.m_freePages * metadata.m_pageSize;
    CHBDmsStatus status = result.status();
    CHBDmsAdministrationStub *stub = this;
    stub->resumeRequest(job.m_client);
    stub->sendMetadata(m_text, freeSize, status);
}

void CHBDmsSqlServiceImpl::processEvent(const CHBDmsJobMessage<CHBSqlJobChangeCollationSettingEvent> &message)
{
    const CHBSqlJobChangeCollationSettingEvent &job = message.m_event;
    const CHBSqlResult &result = message.m_event.m_result;
    const int code = result.m_code;
    if (code) {
        const CHBString &text = message.m_event.m_message;
        reportError(CHBString(collationEvent), code, text);
    }
    CHBDmsStatus status = result.status();
    CHBDmsAdministrationStub *stub = this;
    stub->resumeRequest(job.m_client);
    if (job.m_setting)
        stub->sendLocaleResult(status);
    else
        stub->sendCollationKeyLevelResult(status);
}

void CHBDmsSqlServiceImpl::processEvent(const CHBDmsJobMessage<CHBSqlJobExecuteBatchEvent> &message)
{
    const CHBSqlJobExecuteBatchEvent &job = message.m_event;
    const CHBSqlResult &result = message.m_event.m_result;
    const int code = result.m_code;
    if (code) {
        const CHBString &text = message.m_event.m_message;
        reportError(CHBString(batchEvent), code, text);
    }
    if (job.m_id == DMS_EVENT_INSERT) {
        CHBDmsSourceStub *stub = this;
        stub->resumeRequest(job.m_client);
        CHBDmsStatus status = result.status();
        stub->sendInsertResult(status);
    } else if (job.m_id == DMS_EVENT_UPDATE) {
        CHBDmsSourceStub *stub = this;
        stub->resumeRequest(job.m_client);
        CHBDmsStatus status = result.status();
        stub->sendUpdateResult(status);
    } else if (job.m_id == DMS_EVENT_DELETE) {
        CHBDmsSourceStub *stub = this;
        stub->resumeRequest(job.m_client);
        CHBDmsStatus status = result.status();
        stub->sendDeleteResult(status);
    }
}

void CHBDmsSqlServiceImpl::processEvent(const CHBDmsJobMessage<CHBSqlJobExportDataEvent> &message)
{
    const CHBSqlJobExportDataEvent &job = message.m_event;
    const CHBSqlResult &result = message.m_event.m_result;
    const int code = result.m_code;
    if (code) {
        const CHBString &text = message.m_event.m_message;
        reportError(CHBString(exportEvent), code, text);
    } else if (job.m_id == DMS_EVENT_EXPORT) {
        resumeRequest(job.m_client);
        sendExportResult(result);
    }
}

void CHBDmsSqlServiceImpl::processEvent(const CHBDmsJobMessage<CHBSqlJobQueryEvent> &message)
{
    const CHBSqlJobQueryEvent &job = message.m_event;
    const CHBSqlResult &result = message.m_event.m_result;
    const int code = result.m_code;
    if (code) {
        const CHBString &text = message.m_event.m_message;
        reportError(CHBString(queryEvent), code, text);
    }
    if (job.m_id == DMS_EVENT_DATABASE_JOB) {
        resumeRequest(job.m_client);
        sendTransactionResult(result);
    } else if (job.m_id == DMS_EVENT_QUERY) {
        resumeRequest(job.m_client);
        int position = job.m_position;
        sendQueryResult(result, message.m_event.m_recordset, position);
    }
}

void CHBDmsSqlServiceImpl::processEvent(const CHBDmsJobMessage<CHBSqlJobBackupEvent> &message)
{
    const CHBSqlJobBackupEvent &job = message.m_event;
    const CHBSqlResult &result = message.m_event.m_result;
    m_backup = 0;
    CHBSqlResult error = result;
    const int code = error.m_code;
    if (code) {
        const CHBString &text = message.m_event.m_message;
        reportError(CHBString(backupEvent), code, text);
    }
    if (job.m_id == DMS_EVENT_DATABASE_JOB) {
        CHBDmsAdministrationStub *stub = this;
        stub->resumeRequest(job.m_client);
        CHBDmsStatus status = result.status();
        stub->sendBackupResult(status);
    }
}

void CHBDmsSqlServiceImpl::processEvent(const CHBDmsJobMessage<CHBSqlJobCreateTableEvent> &message)
{
    const CHBSqlJobCreateTableEvent &job = message.m_event;
    const CHBSqlResult &result = message.m_event.m_result;
    const int code = result.m_code;
    if (code) {
        const CHBString &text = message.m_event.m_message;
        reportError(CHBString(createTableEvent), code, text);
    }
    CHBSqlResult error = message.m_event.m_result;
    if (!error.m_code && job.m_version != m_schemaVersion) {
        m_schemaVersion = job.m_version;
        if (m_database && !m_isClosing)
            startJob(new CHBSqlJobGetSchema(0, 0, m_database));
    }
    if (job.m_id == DMS_EVENT_DATABASE_JOB) {
        resumeRequest(job.m_client);
        sendTransactionResult(message.m_event.m_result);
    } else if (job.m_id == DMS_EVENT_SHUTDOWN) {
        if (!m_shutdownResult.m_code)
        {
            CHBDmsStatus status = message.m_event.m_result.status();
            storeShutdownError(message.m_event.m_message, status);
        }
        completeShutdown();
    } else if (job.m_id == DMS_EVENT_DIAGNOSIS) {
        if (!m_shutdownResult.m_code)
        {
            CHBDmsStatus status = message.m_event.m_result.status();
            storeShutdownError(message.m_event.m_message, status);
        }
    }
}
