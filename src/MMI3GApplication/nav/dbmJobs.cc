/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 */
#include "navDatabase.h"

enum EJobState { JOB_IDLE, JOB_STARTED, JOB_RUNNING, JOB_CANCELED, JOB_DONE, JOB_FAILED };

enum { VIRTUAL_SCOUT_JOB = 62, TMC_TABLE_JOB = 70 };

struct SScoutJob {
    int m_kind;
    int m_4;
    int m_request[23];
};

struct SScoutQueue {
    SScoutJob m_job;
    int m_state;
    int m_error;
};

struct STmcTableJob {
    int m_kind;
    int m_4;
    char m_tables[132];
    short m_country;
    short m_table;
    char m_144[12];
};

struct STmcTableQueue {
    STmcTableJob m_job;
    int m_state;
    int m_error;
};

int traceLevel(int module) __asm__("FUN_08e854cc");
void wakeDatabaseTask(int *signal) __asm__("FUN_08e85b10");
int isDatabaseEventSet(int events) __asm__("FUN_08eb01a8");
void printMemoryStatus(const char *text) __asm__("FUN_08eb7dbc");
void checkResources() __asm__("FUN_08ec0a40");
int checkMemory(int a, int b) __asm__("FUN_08ebe448");
int calculateScout(int *request) __asm__("FUN_08ec533c");
int loadTmcTable(char *tables, short country, short table) __asm__("FUN_08eaa4d8");
void prepareTmcTables() __asm__("FUN_08ebdc68");
void finishScoutJob(SScoutQueue *queue) __asm__("FUN_08eb1120");
void initScoutQueue(SScoutQueue *queue) __asm__("FUN_08eb0ff8");
void finishTmcTableJob(STmcTableQueue *queue) __asm__("FUN_08eb148c");
void initTmcTableQueue(STmcTableQueue *queue) __asm__("FUN_08eb136c");
const char *getJobName(int kind) __asm__("FUN_08eb0268");
int startNavJob(const SNavJob *job) __asm__("FUN_08eb03a4");
void checkJobMemory(const char *name) __asm__("FUN_08eb0518");
int startScoutJob(const SScoutJob *job, SScoutQueue *queue) __asm__("FUN_08eb105c");
int executeScoutJob(SScoutQueue *queue) __asm__("FUN_08eb1164");
int getScoutJobState() __asm__("FUN_08eb129c");
int getScoutJobError() __asm__("FUN_08eb12c8");
int getActiveJobState(unsigned int state) __asm__("FUN_08eb12f4");
int isScoutJobActive() __asm__("FUN_08eb1318");
int startTmcTableJob(const STmcTableJob *job) __asm__("FUN_08eb13d0");
int executeTmcTableJob() __asm__("FUN_08eb14d0");
int isTmcTableJobActive() __asm__("FUN_08eb1610");
void attachJobListener(void *result, void *listener) __asm__("FUN_08eb1664");
void detachJobListener() __asm__("FUN_08eb16a8");
extern "C" void *memcpy(void *target, const void *source, unsigned int size);

extern int databaseTaskSignal __asm__("d_09d229f8");
extern short jobStep __asm__("d_09d2259e");
extern short jobPhase __asm__("d_09d2259c");
extern int jobProgress __asm__("d_09d22598");
extern SScoutQueue scoutQueue __asm__("d_09d22c1c");
extern STmcTableQueue tmcTableQueue __asm__("d_09d22a00");

extern const char nONEText[] __asm__("s_0988a258");
extern const char cALCSTARTFENUMText[] __asm__("s_0988a260");
extern const char lAYERText[] __asm__("s_0988a250");
extern const char lOADText[] __asm__("s_0988a274");
extern const char lOADLOCALAREAText[] __asm__("s_0988a240");
extern const char lOADFEATANYKOORDText[] __asm__("s_0988a290");
extern const char lOADEXTPOIINDEXText[] __asm__("s_0988a2a8");
extern const char lOADEXTPOIBLOCKText[] __asm__("s_0988a27c");
extern const char lOADFESATANYTWIDText[] __asm__("s_0988a2bc");
extern const char lOADEXTPOICITIESText[] __asm__("s_0988a2d4");
extern const char iNSTALLText[] __asm__("s_0988a238");
extern const char nINAText[] __asm__("s_0988a30c");
extern const char iNSTALLZFVOICEText[] __asm__("s_0988a314");
extern const char sYSTEMUPDATEText[] __asm__("s_0988a2fc");
extern const char uPDATETOVERSIONText[] __asm__("s_0988a328");
extern const char pREPARESTARTFEText[] __asm__("s_0988a33c");
extern const char pREPAREFULLSCOUTText[] __asm__("s_0988a2e8");
extern const char pREPAREFULLZFText[] __asm__("s_0988a364");
extern const char pREPAREGENERALSCOUTText[] __asm__("s_0988a374");
extern const char pREPAREQUICKSCOUTText[] __asm__("s_0988a350");
extern const char pREPAREVIRTUALSCOUTText[] __asm__("s_0988a38c");
extern const char lOADDYNTMCLOCTABLESText[] __asm__("s_0988a3a4");
extern const char emptyText[] __asm__("s_0988a3bc");
extern const char acdbmStartJobJobPtrText[] __asm__("s_0988a3c0");
extern const char startJobCalledJobTypText[] __asm__("s_0988a444");
extern const char startJobJobLaeuftBereitsText[] __asm__("s_0988a474");
extern const char startJobStarteJobTypText[] __asm__("s_0988a4a0");
extern const char noMemoryStatusBecauseOfText[] __asm__("s_0988a4d0");
extern const char noAcdbmCheckMemoryScoutText[] __asm__("s_0988a4f8");
extern const char noAcdbmCheckMemoryRequestText[] __asm__("s_0988a524");
extern const char memoryCheckFailedAfterDBMText[] __asm__("s_0988a554");
extern const char dbmStartVsvJobJobText[] __asm__("s_0988aa6c");
extern const char dbmStartVsvJobCalledText[] __asm__("s_0988aafc");
extern const char dbmStartVsvJobJobText2[] __asm__("s_0988ab28");
extern const char dbmStartVsvJobStarteText[] __asm__("s_0988ab60");
extern const char dbmExecuteVsvJobQueueText[] __asm__("s_0988ab8c");
extern const char dbmExecuteVsvJobJobText[] __asm__("s_0988abb4");
extern const char logikfehlerJobStatusText[] __asm__("s_0988a620");
extern const char starteVSVJobVomTypText[] __asm__("s_0988abdc");
extern const char ungueltigerVSVJobText[] __asm__("s_0988abfc");
extern const char vSVJobVomTypIstText[] __asm__("s_0988ac74");
extern const char vsvJobFertigText[] __asm__("s_0988aca0");
extern const char dbmInitTltJobJobText[] __asm__("s_0988acb0");
extern const char startTltJobCalledJobText[] __asm__("s_0988ad34");
extern const char startTltJobTLTJobText[] __asm__("s_0988ad5c");
extern const char startJobStarteTLTJobText[] __asm__("s_0988ad90");
extern const char dbmExecuteTltJobJobText[] __asm__("s_0988adb4");
extern const char starteTLTJobVomTypText[] __asm__("s_0988addc");
extern const char ungueltigerTLTJobText[] __asm__("s_0988adfc");
extern const char tLTJobVomTypIstText[] __asm__("s_0988ae74");
extern const char tltJobFertigText[] __asm__("s_0988aea0");

const char *getJobName(int kind)
{
    const char *name;
    switch (kind) {
    case 0:
        name = nONEText;
        break;
    case 10:
        name = cALCSTARTFENUMText;
        break;
    case 6:
        name = lAYERText;
        break;
    case 11:
        name = lOADText;
        break;
    case 13:
        name = lOADLOCALAREAText;
        break;
    case 14:
        name = lOADFEATANYKOORDText;
        break;
    case 15:
        name = lOADEXTPOIINDEXText;
        break;
    case 16:
        name = lOADEXTPOIBLOCKText;
        break;
    case 17:
        name = lOADFESATANYTWIDText;
        break;
    case 19:
        name = lOADEXTPOICITIESText;
        break;
    case 21:
        name = iNSTALLText;
        break;
    case 22:
        name = nINAText;
        break;
    case 23:
        name = iNSTALLZFVOICEText;
        break;
    case 30:
        name = sYSTEMUPDATEText;
        break;
    case 32:
        name = uPDATETOVERSIONText;
        break;
    case 51:
        name = pREPARESTARTFEText;
        break;
    case 52:
        name = pREPAREFULLSCOUTText;
        break;
    case 53:
        name = pREPAREFULLZFText;
        break;
    case 60:
        name = pREPAREGENERALSCOUTText;
        break;
    case 61:
        name = pREPAREQUICKSCOUTText;
        break;
    case 62:
        name = pREPAREVIRTUALSCOUTText;
        break;
    case 70:
        name = lOADDYNTMCLOCTABLESText;
        break;
    default:
        name = emptyText;
        break;
    }
    return name;
}

int startNavJob(const SNavJob *job)
{
    char text[40];
    if (!job) {
        navTrace(xacTraceChannel, acdbmStartJobJobPtrText, -1, 200);
        return -1;
    }
    navTrace(*(const CNavTraceChannel *)0, startJobCalledJobTypText, job->m_kind, getChunkListText(&job->m_request, text, 40));
    navCoreLock();
    if (navJob.m_status) {
        navCoreUnlock();
        navTrace(navInfo, startJobJobLaeuftBereitsText);
        return -2;
    }
    navJob.m_error = 0;
    navJob.m_status = JOB_STARTED;
    memcpy(&navJob, job, NAV_JOB_SIZE);
    if (NAV_BIT(navJob.m_sections, 3))
        navJob.m_sections |= 6;
    if (navJob.m_sections & 14)
        navJob.m_sections |= 64;
    if (navJob.m_options & 14)
        navJob.m_options |= 64;
    jobStep = 0;
    jobPhase = 0;
    jobProgress = 0;
    navCoreUnlock();
    navTrace(navInfo, startJobStarteJobTypText, job->m_kind, getChunkListText(&job->m_request, text, 40));
    wakeDatabaseTask(&databaseTaskSignal);
    return 1;
}

void checkJobMemory(const char *name)
{
    if (!isDatabaseEventSet(4))
        printMemoryStatus(name);
    else
        navTrace(*(const CNavTraceChannel *)0, noMemoryStatusBecauseOfText);
    checkResources();
    if (traceLevel(6) <= 1)
        return;
    if (traceLevel(6) <= 2 && isDatabaseEventSet(16)) {
        navTrace(navInfo, noAcdbmCheckMemoryScoutText);
        return;
    }
    if (traceLevel(6) <= 2 && isDatabaseEventSet(4)) {
        navTrace(navInfo, noAcdbmCheckMemoryRequestText);
        return;
    }
    int error = checkMemory(0, 0);
    if (error)
        navTrace(xacTraceChannel, memoryCheckFailedAfterDBMText, error, 1023);
}

int startScoutJob(const SScoutJob *job, SScoutQueue *queue)
{
    if (__builtin_expect(!job || !queue, 0)) {
        navTrace(xacTraceChannel, dbmStartVsvJobJobText, -1, 1111);
        return -1;
    }
    navTrace(navInfo, dbmStartVsvJobCalledText, job->m_kind);
    navCoreLock();
    if (queue->m_state) {
        navCoreUnlock();
        navTrace(navInfo, dbmStartVsvJobJobText2);
        return -2;
    }
    queue->m_state = JOB_STARTED;
    queue->m_error = 0;
    memcpy(queue, job, sizeof(SScoutJob));
    navCoreUnlock();
    navTrace(navInfo, dbmStartVsvJobStarteText, job->m_kind);
    wakeDatabaseTask(&databaseTaskSignal);
    return 1;
}

int executeScoutJob(SScoutQueue *queue)
{
    if (!queue) {
        navTrace(navInfo, dbmExecuteVsvJobQueueText);
        return -1;
    }
    navCoreLock();
    switch (queue->m_state) {
    case JOB_STARTED:
        break;
    case JOB_CANCELED:
        navTrace(navInfo, dbmExecuteVsvJobJobText);
        queue->m_state = JOB_FAILED;
        navCoreUnlock();
        finishScoutJob(queue);
        return -1;
    default:
        XAC_TRACE(logikfehlerJobStatusText, -1, 1190, queue->m_state);
        queue->m_state = JOB_STARTED;
        break;
    }
    navCoreUnlock();
    navTrace(navInfo, starteVSVJobVomTypText, queue->m_job.m_kind, getJobName(queue->m_job.m_kind));
    int result;
    if (queue->m_job.m_kind == VIRTUAL_SCOUT_JOB) {
        result = calculateScout(queue->m_job.m_request);
    } else {
        XAC_TRACE(ungueltigerVSVJobText, -1, 1208, queue->m_job.m_kind);
        result = -1;
    }
    navTrace(*(const CNavTraceChannel *)0, vSVJobVomTypIstText, queue->m_job.m_kind, result);
    navCoreLock();
    if (result)
        queue->m_state = JOB_FAILED;
    else
        queue->m_state = JOB_DONE;
    queue->m_error = result ? -1 : 0;
    navCoreUnlock();
    finishScoutJob(queue);
    checkJobMemory(vsvJobFertigText);
    return result;
}

int getScoutJobState()
{
    navCoreLock();
    int state = scoutQueue.m_state;
    navCoreUnlock();
    return state;
}

int getScoutJobError()
{
    navCoreLock();
    int error = scoutQueue.m_error;
    navCoreUnlock();
    return error;
}

int getActiveJobState(unsigned int state)
{
    switch (state) {
    case JOB_IDLE:
    case JOB_DONE:
    case JOB_FAILED:
        state = JOB_IDLE;
        break;
    }
    return state;
}

int isScoutJobActive()
{
    navCoreLock();
    int state = getActiveJobState(scoutQueue.m_state);
    scoutQueue.m_state = state;
    if (!state)
        initScoutQueue(&scoutQueue);
    navCoreUnlock();
    return state;
}

int startTmcTableJob(const STmcTableJob *job)
{
    if (!job) {
        navTrace(xacTraceChannel, dbmInitTltJobJobText, -1, 1356);
        return -1;
    }
    navTrace(navInfo, startTltJobCalledJobText, job->m_kind);
    navCoreLock();
    if (tmcTableQueue.m_state) {
        navCoreUnlock();
        navTrace(navInfo, startTltJobTLTJobText);
        return -2;
    }
    tmcTableQueue.m_state = JOB_STARTED;
    tmcTableQueue.m_error = 0;
    memcpy(&tmcTableQueue, job, sizeof(STmcTableJob));
    navCoreUnlock();
    navTrace(navInfo, startJobStarteTLTJobText, job->m_kind);
    wakeDatabaseTask(&databaseTaskSignal);
    return 1;
}

int executeTmcTableJob()
{
    navCoreLock();
    switch (tmcTableQueue.m_state) {
    case JOB_STARTED:
        break;
    case JOB_CANCELED:
        navTrace(navInfo, dbmExecuteTltJobJobText);
        tmcTableQueue.m_state = JOB_FAILED;
        navCoreUnlock();
        finishTmcTableJob(&tmcTableQueue);
        return -1;
    default:
        XAC_TRACE(logikfehlerJobStatusText, -1, 1426, tmcTableQueue.m_state);
        tmcTableQueue.m_state = JOB_STARTED;
        break;
    }
    navCoreUnlock();
    prepareTmcTables();
    navTrace(navInfo, starteTLTJobVomTypText, tmcTableQueue.m_job.m_kind, getJobName(tmcTableQueue.m_job.m_kind));
    int result;
    if (tmcTableQueue.m_job.m_kind == TMC_TABLE_JOB) {
        result = loadTmcTable(tmcTableQueue.m_job.m_tables, tmcTableQueue.m_job.m_country, tmcTableQueue.m_job.m_table);
    } else {
        XAC_TRACE(ungueltigerTLTJobText, -1, 1454, tmcTableQueue.m_job.m_kind);
        result = -1;
    }
    navTrace(*(const CNavTraceChannel *)0, tLTJobVomTypIstText, navJob.m_kind, result);
    navCoreLock();
    if (result)
        tmcTableQueue.m_state = JOB_FAILED;
    else
        tmcTableQueue.m_state = JOB_DONE;
    tmcTableQueue.m_error = result ? -1 : 0;
    navCoreUnlock();
    finishTmcTableJob(&tmcTableQueue);
    checkJobMemory(tltJobFertigText);
    return result;
}

int isTmcTableJobActive()
{
    navCoreLock();
    int state = getActiveJobState(tmcTableQueue.m_state);
    tmcTableQueue.m_state = state;
    if (!state)
        initTmcTableQueue(&tmcTableQueue);
    navCoreUnlock();
    return state;
}

void attachJobListener(void *result, void *listener)
{
    navCoreLock();
    navJob.m_hasListener = 1;
    navJob.m_result = result;
    navJob.m_listener = listener;
    navCoreUnlock();
}

void detachJobListener()
{
    navCoreLock();
    navJob.m_hasListener = 0;
    navJob.m_result = 0;
    navJob.m_listener = 0;
    navCoreUnlock();
}
