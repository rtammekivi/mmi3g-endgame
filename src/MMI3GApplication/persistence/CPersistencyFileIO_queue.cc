/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBByteStreamC1Ev=0x0807dd08 _ZN13CHBByteStreamD1Ev=0x0807d524 _Znwj=0x0807e738 _ZdaPv=0x0807e3c4 _ZdlPv=0x0807e414 _ZN21CPersistencyFileIOJobC1Ev=0x08523200 _ZN21CPersistencyFileIOJobD1Ev=0x0851a6c0 _ZN21CPersistencyFileIOJobC1ERKS_=0x0851add0 _ZN7CHBListI21CPersistencyFileIOJobE6appendERKS0_=0x0851ecd4 _ZN7CHBListI21CPersistencyFileIOJobE5firstEv=0x0851b6b8 _ZN7CHBListI21CPersistencyFileIOJobE11removeFirstEv=0x08519348 _ZN7CHBListI21CPersistencyFileIOJobEixEi=0x0851b67c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 sprintf=0x0804bf58 */
#include "CPersistencyFileIO.h"

extern const CHBTraceInfo tiFileIO __asm__("d_09cdf570");
extern const CHBTraceInfo tiTestMountPoint __asm__("d_09cdf564");
extern const char sEmpty[] __asm__("s_0954b7a0");
extern const char sProfileFile[] __asm__("s_0954c4b0");
extern const char sUnderscore[] __asm__("s_0954c4c8");
extern const char sProfileNumber[] __asm__("s_0954c4cc");
extern const char sGeneralFile[] __asm__("s_0954c4e4");
extern const char sTestMountPointAdded[] __asm__("s_0954ce8c");
extern const char sLeftSection[] __asm__("s_0954ced0");
extern const char sStoreProfile[] __asm__("s_0954cee8");
extern const char sStoreProfileNew[] __asm__("s_0954cf0c");
extern const char sStoreGeneral[] __asm__("s_0954cf3c");
extern const char sStoreGeneralNew[] __asm__("s_0954cf50");
extern const char sAddFile[] __asm__("s_0954cf70");
extern const char sAddNoFile[] __asm__("s_0954cf98");
extern const char sAdded[] __asm__("s_0954cfc0");

void *operator new(unsigned) throw();
extern "C" int sprintf(char *text, const char *fmt, ...);
void hbWakeThread(unsigned short id) __asm__("FUN_08083dcc");

void CPersistencyFileIO::addTestMountPointTransaction()
{
    CHBTrace trace(&tiTestMountPoint);
    CPersistencyFileIOJob job;
    job.m_type = 3;
    job.m_data = 0;
    job.m_size = 0;
    job.m_fileName = 0;
    job.m_response.m_sessionId = -99;
    job.m_response.m_responseId = -99;
    job.m_response.m_roleName = sEmpty;
    job.m_response.m_profile = -1;
    job.m_response.m_setId = -1;
    job.m_response.m_requestType = 4;
    m_mutex.lock();
    m_jobs.append(job);
    trace.info(sTestMountPointAdded, m_jobs.count());
    m_mutex.unlock();
    trace.info(sLeftSection);
}

int CPersistencyFileIO::storeProfileData(const CPersistencyResponse &response, const CHBByteStream &data, int early)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sStoreProfile, response.m_profile);
    CHBString *fileName = new CHBString(sProfileFile);
    fileName->append(response.m_roleName);
    fileName->append(sUnderscore);
    char number[8];
    sprintf(number, sProfileNumber, response.m_profile);
    fileName->append(number);
    CPersistencyFileIOJob job;
    job.m_type = 1;
    job.m_data = copyStream(data);
    job.m_size = data.size();
    job.m_fileName = fileName;
    job.m_isEarly = early;
    job.m_response = response;
    addTestMountPointTransaction();
    return queueJob(job);
}

int CPersistencyFileIO::storeProfileData(const CPersistencyResponse &response, const CPersistencyFile &file)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sStoreProfileNew, file.header().profile());
    CHBString *fileName = new CHBString(sProfileFile);
    fileName->append(file.header().roleName());
    fileName->append(sUnderscore);
    char number[8];
    char *text = number;
    sprintf(text, sProfileNumber, file.header().profile());
    fileName->append(text);
    CPersistencyFileIOJob job;
    job.m_type = 1;
    job.m_fileName = fileName;
    job.m_file = file;
    job.m_response = response;
    addTestMountPointTransaction();
    return queueJob(job);
}

int CPersistencyFileIO::storeGeneralData(const CPersistencyResponse &response, const CHBByteStream &data, int early)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sStoreGeneral);
    CHBString *fileName = new CHBString(sGeneralFile);
    fileName->append(response.m_roleName);
    CPersistencyFileIOJob job;
    job.m_type = 1;
    job.m_data = copyStream(data);
    job.m_size = data.size();
    job.m_fileName = fileName;
    job.m_isEarly = early;
    job.m_response = response;
    addTestMountPointTransaction();
    return queueJob(job);
}

int CPersistencyFileIO::storeGeneralData(const CPersistencyResponse &response, const CPersistencyFile &file)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sStoreGeneralNew);
    CHBString *fileName = new CHBString(sGeneralFile);
    fileName->append(file.header().roleName());
    CPersistencyFileIOJob job;
    job.m_type = 1;
    job.m_fileName = fileName;
    job.m_file = file;
    job.m_response = response;
    addTestMountPointTransaction();
    return queueJob(job);
}

int CPersistencyFileIO::queueJob(const CPersistencyFileIOJob &job)
{
    CHBTrace trace(&tiFileIO);
    if (job.m_fileName)
        trace.info(sAddFile, job.m_fileName->c_str());
    else
        trace.info(sAddNoFile);
    m_mutex.lock();
    m_jobs.append(job);
    trace.info(sAdded, m_jobs.count());
    m_mutex.unlock();
    trace.info(sLeftSection);
    hbWakeThread(m_threadId);
    return 1;
}
