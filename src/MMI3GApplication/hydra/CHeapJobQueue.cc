/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN13CHeapJobQueueC1Et=0x080b818c _ZN13CHeapJobQueueD1Ev=0x080b81c0 _ZN6CMutexC1EPKc=0x080b63fc _ZN6CMutexD1Ev=0x080b6618 _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CHeapJobQueue.h"
#include "CHeapJobBase.h"
#include "CHeapLock.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceDestroy __asm__("d_093df778");
extern const CGnTraceContext traceInsertJob __asm__("d_093df784");
extern const CGnTraceContext traceFindIndex __asm__("d_093df790");
extern const CGnTraceContext traceFinish __asm__("d_093df79c");
extern const CGnTraceContext traceWaitFor __asm__("d_093df7a8");
extern const CGnTraceContext traceInvalidateDataBuffer __asm__("d_093df7b4");
extern const CGnTraceContext tracePerformTask __asm__("d_093df7c0");
extern const char s_jobQueue[] __asm__("s_093df424");
extern const char s_newVector[] __asm__("s_093df46c");
extern const char s_noQueueMemory[] __asm__("s_093df478");
extern const char s_notAllocated[] __asm__("s_093df4a4");
extern const char s_noJobQueue[] __asm__("s_093df4c0");
extern const char s_jobPointer[] __asm__("s_093df4ec");
extern const char s_nullJob[] __asm__("s_093df4f0");
extern const char s_indexValid[] __asm__("s_093df544");
extern const char s_invalidIndex[] __asm__("s_093df580");
extern const char s_jobVanished[] __asm__("s_093df594");
extern const char s_newIndexValid[] __asm__("s_093df5e0");
extern const char s_errorFinishing[] __asm__("s_093df630");
extern const char s_jobQueueIsThis[] __asm__("s_093df644");
extern const char s_jobIdInRange[] __asm__("s_093df678");
extern const char s_alreadyFinished[] __asm__("s_093df6a0");
extern const char s_job[] __asm__("s_093df6cc");
extern const char s_noJob[] __asm__("s_093df6d0");
extern const char s_jobIdUsed[] __asm__("s_093df730");
extern const char s_invalidJobId[] __asm__("s_093df74c");

CHeapJobQueue::CHeapJobQueue(unsigned short initialJobId) : m_mutex(s_jobQueue)
{
    CGnTraceNull first;
    CGnTraceNull second;
    m_nextJobId = initialJobId;
    m_jobs = 0;
    m_jobAmount = 0;
    m_capacity = 0;
    m_errors[0] = 0;
}

CHeapJobQueue::~CHeapJobQueue()
{
    CGnTraceScope trace(&traceDestroy);
    CHeapLock lock(m_mutex);
    if (m_jobs) {
        delete[] m_jobs;
        m_jobs = 0;
        m_jobAmount = 0;
        m_capacity = 0;
    }
    lock.unlock();
}

unsigned short CHeapJobQueue::insertJob(CHeapJobBase *const job)
{
    CGnTraceScope trace(&traceInsertJob);
    CHeapLock lock(m_mutex);
    if (m_jobAmount >= m_capacity || !m_jobs) {
        int capacity = m_jobAmount * 2 + 10;
        CHeapJobBase **jobs = new CHeapJobBase *[capacity];
        if (!jobs)
            GN_ASSERT(&traceInsertJob, GnError, 74, s_newVector, (s_noQueueMemory));
        if (!jobs)
            return 0;
        if (m_jobs) {
            for (int i = 0; i < m_jobAmount; i++)
                jobs[i] = m_jobs[i];
            delete[] m_jobs;
        }
        m_jobs = jobs;
        m_capacity = capacity;
    }
    m_jobs[m_jobAmount] = job;
    m_jobAmount++;
    if (job->m_jobQueue)
        GN_ASSERT(&traceInsertJob, GnError, 92, s_noJobQueue, (s_notAllocated));
    job->m_jobQueue = this;
    unsigned short jobId = m_nextJobId++;
    if (!jobId)
        jobId = m_nextJobId++;
    job->m_error = 0;
    m_errors[jobId & 63] = 0;
    job->m_jobId = jobId;
    return jobId;
}

int CHeapJobQueue::findJobIndex(unsigned jobId)
{
    CGnTraceScope trace(&traceFindIndex);
    if (m_jobs) {
        for (int i = 0; i < m_jobAmount; i++) {
            if (!m_jobs[i])
                GN_ASSERT(&traceFindIndex, GnError, 119, s_jobPointer, (s_nullJob));
            else if (m_jobs[i]->m_jobId == jobId)
                return i;
        }
    }
    return -1;
}

void CHeapJobQueue::finishJob(unsigned jobId, int error)
{
    CGnTraceScope trace(&traceFinish);
    CHeapLock lock(m_mutex);
    int index = findJobIndex(jobId);
    if (!(index >= 0 && index < m_jobAmount && m_jobs))
        GN_ASSERT(&traceFinish, GnError, 140, s_indexValid, (s_invalidIndex));
    if (index >= 0 && index < m_jobAmount && m_jobs) {
        CHeapJobBase *job = m_jobs[index];
        if (!job) {
            GN_ASSERT(&traceFinish, GnError, 144, s_jobPointer, (s_nullJob));
        } else {
            int succeeded = error == 0;
            job->m_error = succeeded;
            m_errors[jobId & 63] = succeeded;
            if (job->m_callback) {
                lock.unlock();
                job->m_callback(job);
                lock.lock(&m_mutex);
                int newIndex = findJobIndex(jobId);
                if (!(newIndex >= 0 && newIndex < m_jobAmount && m_jobs[newIndex] == job))
                    GN_ASSERT(&traceFinish, GnError, 161, s_newIndexValid, (s_jobVanished, jobId, index, newIndex));
                index = newIndex;
            }
            job->finish(error);
            job->freeJob();
            if (job->m_jobQueue != this)
                GN_ASSERT(&traceFinish, GnError, 174, s_jobQueueIsThis, (s_errorFinishing));
            job->m_jobQueue = 0;
        }
        if (index >= 0 && index < m_jobAmount && m_jobs[index] == job) {
            m_jobs[index] = m_jobs[m_jobAmount - 1];
            m_jobs[m_jobAmount - 1] = 0;
            m_jobAmount--;
        }
    }
}

int CHeapJobQueue::waitForJob(unsigned jobId, int locked)
{
    CGnTraceScope trace(&traceWaitFor);
    if (!locked)
        m_mutex.lock();
    int index = findJobIndex(jobId);
    if (index < 0 || !m_jobs) {
        m_mutex.unlock();
        if (!(jobId > 0 && m_nextJobId > jobId))
            GN_ASSERT(&traceWaitFor, GnError, 210, s_jobIdInRange, (s_alreadyFinished));
        return m_errors[jobId & 63];
    }
    CHeapJobBase *job = m_jobs[index];
    if (!job) {
        GN_ASSERT(&traceWaitFor, GnError, 218, s_job, (s_noJob));
        m_mutex.unlock();
        return false;
    }
    int waited = job->waitJob(&m_mutex);
    return waited && job->m_error;
}

bool CHeapJobQueue::isPending(unsigned jobId)
{
    CHeapLock lock(m_mutex);
    return findJobIndex(jobId) >= 0;
}

void CHeapJobQueue::invalidateJobDataBuffer(unsigned jobId)
{
    CGnTraceScope trace(&traceInvalidateDataBuffer);
    if (!(m_nextJobId > jobId))
        GN_ASSERT(&traceInvalidateDataBuffer, GnError, 275, s_jobIdUsed, (s_invalidJobId));
    CHeapLock lock(m_mutex);
    int index = findJobIndex(jobId);
    if (index >= 0 && m_jobs && m_jobs[index])
        m_jobs[index]->invalidateDataBuffer();
}

bool CHeapJobQueue::performTask(CHeapJobTask *task, unsigned jobId)
{
    CGnTraceScope trace(&tracePerformTask);
    if (!(m_nextJobId > jobId))
        GN_ASSERT(&tracePerformTask, GnError, 291, s_jobIdUsed, (s_invalidJobId));
    CHeapLock lock(m_mutex);
    int index = findJobIndex(jobId);
    if (index >= 0 && m_jobs && m_jobs[index])
        return task->perform(m_jobs[index]);
    return false;
}
