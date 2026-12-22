/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN21CPersistencyFileIOJobC1Ev=0x08523200 _ZN21CPersistencyFileIOJobD1Ev=0x0851a6c0 _ZN21CPersistencyFileIOJobC1ERKS_=0x0851add0 _ZN16CPersistencyFileC1ERKS_=0x0851ad8c */
#include "CPersistencyFileIO.h"
#include "CPersistencySysCtrl.h"

void *operator new(unsigned) throw();

extern const CHBTraceInfo tiFileIO __asm__("d_09cdf570");
extern const CHBTraceInfo tiFiles __asm__("d_09cdf540");
extern const char sEmpty[] __asm__("s_0954b7a0");
extern const char sDeleteFiles[] __asm__("s_0954bfbc");
extern const char sTransactionResponse[] __asm__("s_0954bff0");
extern const char sExportFiles[] __asm__("s_0954c01c");
extern const char sTimerEvent[] __asm__("s_0954c03c");
extern const char sCleanupTimedOut[] __asm__("s_0954c058");

void CPersistencyFileIO::deleteFiles(int files, signed char profile)
{
    CHBTrace trace(&tiFiles);
    trace.info(sDeleteFiles, files, profile, isFullyOperable());
    CPersistencyFileIOJob job;
    job.m_type = 8;
    job.m_32 = 0;
    job.m_exportPath = 0;
    job.m_normalData = 0;
    job.m_response.m_sessionId = -1;
    job.m_response.m_responseId = 0x80000009;
    job.m_files = files;
    job.m_response.m_requestType = 1;
    job.m_response.m_deletedFiles = -1;
    job.m_profile = profile;
    queueJob(job);
}

void CPersistencyFileIO::queueTransactionResponse(const CPersistencyResponse &response)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sTransactionResponse, response.m_sessionId);
    CPersistencyFileIOJob job;
    job.m_type = 6;
    job.m_28 = 0;
    job.m_32 = 0;
    job.m_exportPath = 0;
    job.m_normalData = 0;
    job.m_response = response;
    queueJob(job);
}

int CPersistencyFileIO::exportFiles(const CHBString &path)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sExportFiles, path.c_str());
    CHBString *exportPath = new CHBString(path);
    CPersistencyFileIOJob job;
    job.m_type = 2;
    job.m_28 = 0;
    job.m_32 = 0;
    job.m_response.m_sessionId = -99;
    job.m_response.m_responseId = 0x80000002;
    job.m_exportPath = exportPath;
    job.m_response.m_roleName = sEmpty;
    job.m_response.m_profile = -1;
    job.m_response.m_setId = -1;
    job.m_response.m_requestType = 1;
    return queueJob(job);
}

void CPersistencyFileIO::processEvent(const CHBTimerEvent *event)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sTimerEvent);
    if (isSameTimer(event->timer(), *m_cleanupTimer)) {
        trace.info(sCleanupTimedOut);
        m_cleanupTimer->stop();
        CPersistencyFileIOJob job;
        job.m_type = 9;
        queueJob(job);
    }
}

CPersistencyFileIOJob::CPersistencyFileIOJob(const CPersistencyFileIOJob &job)
    : m_type(job.m_type), m_4(job.m_4), m_response(job.m_response), m_28(job.m_28), m_32(job.m_32),
      m_journalId(job.m_journalId), m_exportPath(job.m_exportPath), m_normalData(job.m_normalData),
      m_file(job.m_file), m_468(job.m_468), m_files(job.m_files), m_profile(job.m_profile)
{
}
