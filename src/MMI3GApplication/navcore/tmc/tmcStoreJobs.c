/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 */
#include "tmcDataManager.h"
#include "tmcMessageDetail.h"

extern const char s_noName[] __asm__("s_0942d55c");
extern const char s_sendLanguage[] __asm__("s_0942d560");
extern const char s_sendClear[] __asm__("s_0942d57c");
extern const char s_sendTable[] __asm__("s_0942d594");
extern const char s_sendRouteId[] __asm__("s_0942d5bc");
extern const char s_sendSourceEvent[] __asm__("s_0942d5d4");
extern const char s_maximumPending[] __asm__("s_0942d5fc");
extern const char s_wrongRequest[] __asm__("s_0942d614");
extern const char s_received[] __asm__("s_0942d640");
extern const char s_handleIncomingJob[] __asm__("s_0942d658");

enum {
    TMC_JOB_LOCATION_TABLES = 0x13ec,
    TMC_JOB_CURRENT_COUNTRY = 0x13f4,
    TMC_JOB_REQUEST_SOURCES = 0x13f5,
    TMC_JOB_CONTROL_SOURCE = 0x1403,
    TMC_JOB_SOURCE_EVENT = 0x1409,
    TMC_JOB_SOURCE_TABLE = 0x140c,
    TMC_JOB_MEMORY_COMMAND = 0x1484,
    TMC_JOB_MESSAGE_DETAIL = 0x1487,
    TMC_JOB_ROUTE_ID = 0x1493
};

typedef struct TmcLanguageJob {
    int m_request;
    int m_type;
    unsigned m_language;
    char m_text[272];
} TmcLanguageJob;

typedef struct TmcLocationTableJob {
    int m_request;
    int m_type;
    int m_remaining;
    int m_countryCode;
    int m_tableNumber;
    int m_language;
    char m_text[260];
} TmcLocationTableJob;

typedef struct TmcSourceEvent {
    int m_source;
    unsigned m_time;
    unsigned char m_countryCode;
    unsigned char m_tableNumber;
    short m_reserved10;
    int m_data[2];
} TmcSourceEvent;

typedef struct TmcSourceEventJob {
    int m_request;
    int m_type;
    TmcSourceEvent m_event;
    int m_data[64];
} TmcSourceEventJob;

typedef struct TmcIncomingJob {
    int m_request;
    int m_type;
    int m_data[1];
} TmcIncomingJob;

typedef struct TmcTableIterator {
    int m_data[2];
} TmcTableIterator;

extern int s_languageTime __asm__("d_09a32bd8");
extern int s_highestPending __asm__("d_09a32bdc");

int tmcActiveService(void) __asm__("FUN_0826812c");
int tmcActiveCountry(void) __asm__("FUN_082680e0");
const char *tmcCountryName(int country) __asm__("FUN_0827cda4");
int tmcCountryOf(unsigned char countryCode, unsigned char tableNumber) __asm__("FUN_08255fd8");
int tmcTablesVersion(void) __asm__("FUN_08ea45cc");
int tmcFirstTable(TmcTableIterator *iterator, unsigned char *countryCode, unsigned char *tableNumber, int data)
    __asm__("FUN_08ea485c");
int tmcNextTable(TmcTableIterator *iterator, unsigned char *countryCode, unsigned char *tableNumber, int data)
    __asm__("FUN_08ea47b4");
int tmcRouteCount(void) __asm__("FUN_082622f0");
int tmcCurrentRouteId(void) __asm__("FUN_082622bc");
int tmcPendingJobs(TmcJobQueue *queue) __asm__("FUN_0825f148");
TmcIncomingJob *tmcReceiveJob(TmcJobQueue *queue) __asm__("FUN_0825f160");
int tmcReleaseJob(TmcJobQueue *queue) __asm__("FUN_0825f1a0");
void tmcSendSourceEvent(TmcMessageStorage *storage, const TmcSourceEvent *event) __asm__("FUN_0825ae30");

void tmcUpdateLanguage(TmcMessageStorage *const storage)
{
    TmcLanguageJob job;
    const int service = tmcActiveService();
    const int country = tmcActiveCountry();
    unsigned language = 0;
    const char *name = s_noName;
    if (service != -2 && country != 0) {
        const unsigned char *const text = (const unsigned char *)tmcCountryName(country);
        if (text && text[0]) {
            name = (const char *)text;
            language = (text[0] << 8) | text[1];
        }
    }
    if (storage->m_language != language) {
        if (s_languageTime == -1 || tmcTime() - s_languageTime > 1500) {
            job.m_request = 0;
            job.m_type = TMC_JOB_CURRENT_COUNTRY;
            job.m_text[0] = 0;
            job.m_language = language;
            tmcTrace(&tmcTraceInfo, s_sendLanguage, TMC_JOB_CURRENT_COUNTRY, jobName(TMC_JOB_CURRENT_COUNTRY), name, job.m_text);
            if (sendJob(storage->m_queue, &job, 260, 1)) {
                const int now = tmcTime();
                s_languageTime = now == -1 ? 0 : now;
            } else {
                s_languageTime = -1;
                storage->m_language = language;
            }
        }
    }
}

int tmcClearLocationTables(TmcMessageStorage *const storage)
{
    TmcLocationTableJob job;
    int result = -1;
    memset(&job, 0, sizeof(job));
    job.m_request = 0;
    job.m_type = TMC_JOB_LOCATION_TABLES;
    job.m_remaining = -1;
    tmcTrace(&tmcTraceDebug, s_sendClear, TMC_JOB_LOCATION_TABLES, jobName(TMC_JOB_LOCATION_TABLES));
    result = sendJob(storage->m_queue, &job, 272, 1);
    if (result)
        storage->m_tablesSent = 0;
    return result;
}

int tmcSendLocationTables(TmcMessageStorage *const storage)
{
    TmcLocationTableJob job;
    unsigned char countryCode;
    unsigned char tableNumber;
    TmcTableIterator iterator;
    int result;
    int version;
    if (storage->m_tablesSent) {
        result = tmcClearLocationTables(storage);
        if (result < 0)
            return result;
    }
    version = tmcTablesVersion();
    if (version < 0)
        return version - 10;
    memset(&job, 0, sizeof(job));
    job.m_request = 0;
    job.m_type = TMC_JOB_LOCATION_TABLES;
    {
        int count = 0;
        int status = tmcFirstTable(&iterator, &countryCode, &tableNumber, 0);
        while (status >= 0) {
            if ((unsigned char)(countryCode - 1) < 15 && tableNumber && tableNumber < 64)
                count++;
            status = tmcNextTable(&iterator, &countryCode, &tableNumber, 0);
        }
        if (status != -1)
            return -2;
        status = tmcFirstTable(&iterator, &countryCode, &tableNumber, 0);
        while (count > 0 && status >= 0) {
            if ((unsigned char)(countryCode - 1) < 15 && tableNumber && tableNumber < 64) {
                int language = 0;
                const int country = tmcCountryOf(countryCode, tableNumber);
                const char *const name = tmcCountryName(country);
                if (!country)
                    break;
                if (name && name[0])
                    language = (name[0] << 8) | name[1];
                count--;
                job.m_remaining = count;
                job.m_countryCode = countryCode;
                job.m_tableNumber = tableNumber;
                job.m_language = language;
                job.m_text[0] = 0;
                tmcTrace(&tmcTraceDebug, s_sendTable, job.m_type, jobName(job.m_type), count, countryCode, tableNumber,
                         (char)(language >> 8), (char)language, job.m_text);
                if (sendJob(storage->m_queue, &job, 272, 1) < 0)
                    break;
            }
            status = tmcNextTable(&iterator, &countryCode, &tableNumber, 0);
        }
        if (status != -1 || count || tmcTablesVersion() != version) {
            result = -3;
            tmcClearLocationTables(storage);
        } else {
            result = 1;
            storage->m_tablesVersion = version;
            storage->m_tablesSent = result;
        }
    }
    return result;
}

void tmcUpdateLocationTables(TmcMessageStorage *const storage)
{
    const int version = tmcTablesVersion();
    if (version < 0) {
        if (storage->m_tablesSent)
            tmcClearLocationTables(storage);
    } else {
        const int changed = version != storage->m_tablesVersion; if (!storage->m_tablesSent || changed)

            tmcSendLocationTables(storage);
        storage->m_tablesVersion = version;
    }
}

void tmcUpdateRouteId(TmcMessageStorage *const storage)
{
    TmcValueJob job;
    int routeId = 0;
    if (tmcRouteCount() > 0)
        routeId = tmcCurrentRouteId();
    if (routeId != storage->m_routeId) {
        job.m_request = 0;
        job.m_type = TMC_JOB_ROUTE_ID;
        job.m_value = routeId;
        tmcTrace(&tmcTraceInfo, s_sendRouteId, TMC_JOB_ROUTE_ID, jobName(TMC_JOB_ROUTE_ID), routeId);
        if (sendJob(storage->m_queue, &job, 4, 1) >= 0)
            storage->m_routeId = routeId;
    }
}

void tmcSendSourceEvent(TmcMessageStorage *const storage, const TmcSourceEvent *const event)
{
    TmcSourceEventJob job;
    memset(&job, 0, sizeof(job));
    job.m_request = 0;
    job.m_type = TMC_JOB_SOURCE_EVENT;
    memcpy(&job.m_event, event, sizeof(job.m_event));
    tmcTrace(&tmcTraceInfo, s_sendSourceEvent, job.m_type, jobName(job.m_type), event->m_source, event->m_time,
             event->m_countryCode, event->m_tableNumber);
    sendJob(storage->m_queue, &job, 20, 1);
}

int tmcHandleJobs(TmcMessageStorage *const storage, int state)
{
    int result = 0;
    int pending;
    unsigned count;
    state &= ~0x30000;
    pending = tmcPendingJobs(storage->m_queue);
    if (pending > s_highestPending) {
        s_highestPending = pending;
        tmcTrace(&tmcTraceInfo, s_maximumPending, pending);
    }
    count = 0;
    while (pending > 0) {
        TmcIncomingJob *job;
        int known;
        count++;
        pending--;
        job = tmcReceiveJob(storage->m_queue);
        if (!job)
            break;
        known = 0;
        switch (job->m_type) {
        case TMC_JOB_REQUEST_SOURCES:
            tmcRequestServices(&storage->m_sources, job->m_type, job->m_request, job->m_data);
            known = 1;
            break;
        case TMC_JOB_CONTROL_SOURCE:
            tmcDriverCommand(&storage->m_sources, job->m_type, job->m_request, (TmcDriverCommand *)job->m_data);
            known = 1;
            break;
        case TMC_JOB_SOURCE_TABLE:
            tmcUpdateSource(&storage->m_sources, job->m_type, job->m_request, (TmcSourceUpdate *)job->m_data);
            known = 1;
            break;
        case TMC_JOB_MEMORY_COMMAND:
            tmcMemoryCommand(storage, job->m_data[0]);
            known = 1;
            break;
        case TMC_JOB_MESSAGE_DETAIL:
            tmcSendDetail(storage, job->m_type, job->m_request, (const TmcDetailRequest *)job->m_data);
            known = 1;
            break;
        default:
            tmcTrace(&tmcTraceError, s_wrongRequest, job->m_type, jobName(job->m_type));
            break;
        }
        if (tmcReleaseJob(storage->m_queue) < 0)
            break;
        if (!known) {
            tmcTrace(&tmcTraceDebug, s_received, job->m_type, jobName(job->m_type));
            sendError(storage->m_queue, job->m_request, job->m_type, -2, s_handleIncomingJob);
        }
        if ((state & 0x2aaaa) && count > 3)
            break;
    }
    pending = tmcPendingJobs(storage->m_queue);
    if (pending > 8)
        result = 0x20000;
    else if (pending > 0)
        result = 0x10000;
    return result;
}
