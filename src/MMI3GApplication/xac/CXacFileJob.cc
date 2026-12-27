/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/xac */
/* asmtree-syms: _ZN8CHeapJobC2Ev=0x08ca7748 _ZTV11CXacFileJob=0x0982d168 _ZN11CXacFileJobC1Ev=0x08cf4da4 memset=0x0804b7cc memcpy=0x08049910 strncpy=0x0804b1ac _ZN16CHeapFileJobPoolC2EiiP18IXacFileJobFactory=0x08cc49b4 _ZTV15CXacFileJobPool=0x0982d190 _ZN15CXacFileJobPoolC1Eii=0x08cf507c */
#include "CXacFileJob.h"

extern "C" void *memset(void *memory, int value, unsigned size);
extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" char *strncpy(char *target, const char *source, unsigned size);

extern const CGnTraceContext traceHandleJobFail __asm__("d_0982d350");
extern const CGnTraceContext traceStart __asm__("d_0982d35c");
extern const CGnTraceContext traceReadFromFile __asm__("d_0982d368");
extern const char s_jobQueue[] __asm__("s_0982d28c");
extern const char s_empty[] __asm__("s_0982d298");
extern const char s_isNotStarted[] __asm__("s_0982d2b8");
extern const char s_loader[] __asm__("s_0982d2c8");
extern const char s_job[] __asm__("s_0982d34c");

CXacFileJob::CXacFileJob() : m_memory(0), m_offset(0), m_size(0), m_loadedSize(0), m_264(0)
{
}

void CXacFileJob::handleJobFail(int error)
{
    CGnTraceScope trace(&traceHandleJobFail);
    if (m_memory)
        memset(m_memory, 0, m_size);
    if (!m_jobQueue)
        GN_ASSERT(&traceHandleJobFail, GnError, 145, s_jobQueue, (s_empty));
    if (m_jobQueue)
        m_jobQueue->finishJob(m_jobId, error);
}

void CXacFileJob::startLoading()
{
    CGnTraceScope trace(&traceStart);
    if (m_10[0])
        GN_ASSERT(&traceStart, GnError, 120, s_isNotStarted, (s_empty));
    m_10[0] = true;
    if (!m_loader)
        GN_ASSERT(&traceStart, GnError, 123, s_loader, (s_empty));
    if (!m_loader || !m_loader->load(this))
        handleJobFail(5);
}

static inline bool isMissing(const void *memory)
{
    return !memory;
}

static inline int isInside(UInt64 end, UInt64 limit, const void *data)
{
    int result = !(end > limit || data == 0);
    return result;
}

void CXacFileJob::addData(const void *data, UInt64 offset, UInt32 size)
{
    char text[24];
    if (isMissing(m_memory)) {
        m_error = 0;
    } else if (offset <= m_offset + m_loadedSize && size + offset > m_offset + m_loadedSize &&
               isInside(size + offset, m_offset + m_size, data)) {
        if (offset != m_offset + m_loadedSize)
            m_loadedSize = (UInt32)offset - (UInt32)m_offset;
        memcpy((char *)m_memory + m_loadedSize, data, size);
        m_loadedSize += size;
        if (m_loadedSize != m_size)
            return;
        m_error = 1;
    } else {
        if (offset > m_offset + m_loadedSize || (size += m_loadedSize) > m_size)
            m_error = 0;
        return;
    }
    m_jobQueue->finishJob(m_jobId, m_error ? 0 : 5);
}

CXacFileJobPool::CXacFileJobPool(int amount, int reserve) : CHeapFileJobPool(amount, reserve, getPool())
{
}

CXacFileJob *CXacFileJob::create(CXacHeapFileLoader *loader, const char *name, UInt64 offset, UInt32 size,
                                 void *memory)
{
    CXacFileJob *job = xacFileJobs.getJob(loader);
    if (job) {
        job->initialize(0, loader, false);
        job->m_memory = memory;
        job->m_offset = offset;
        job->m_size = size;
        strncpy(job->m_name, name ? name : s_empty, NameSize);
        job->m_name[NameSize - 1] = 0;
    }
    return job;
}

Bool CXacFileJob::readFromFile(CXacHeapFileLoader *loader, CHeapJobQueue *queue, const char *name, UInt32 size,
                               UInt64 offset, void *memory)
{
    CGnTraceScope trace(&traceReadFromFile);
    CXacFileJob *job = create(loader, name, offset, size, memory);
    if (!job)
        GN_ASSERT(&traceReadFromFile, GnError, 41, s_job, (s_empty));
    if (!job)
        return false;
    int jobId = queue->insertJob(job);
    if (!jobId) {
        job->freeJob();
        return false;
    }
    job->start();
    Bool isRead = queue->waitForJob(jobId, false);
    queue->invalidateJobDataBuffer(jobId);
    return isRead;
}

CHeapJobBase *CXacFileJobPool::createFileJob()
{
    return new CXacFileJob;
}
